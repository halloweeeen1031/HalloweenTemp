# 2. const / 非 const オーバーロードの重複排除

## 概要
- `std::as_const()` と `const_cast` を利用することで、非 `const` 関数の実装を `const` 関数の呼び出しに委譲し、コードの重複を防ぐ。
- ただし、処理内容が「`const` かどうか」の違い以外同一で、戻り値の `const` 性だけが異なる場合のみ適用する。

## なぜ行うのか？

### 再利用性と保守性
- ロジックが一か所にまとまるため、仕様変更時の修正が容易になる。

```cpp
// before: nullptr を返す条件を追加したいけど、変更箇所が複数ある。
int* find()
{
    // 修正箇所 1
    if (mValue == 0)
    {
        return nullptr;
    }
    return &mValue;
}
const int* find() const
{
    // 修正箇所 2
    if (mValue == 0)
    {
        return nullptr;
    }
    return &mValue;
}
```
```cpp
// after: const 関数の実装を変更するだけで解決
int* find()
{
    return const_cast<int*>(std::as_const(*this).find());
}
const int* find() const
{
    // ここに条件を追加するのみ
    if (mValue == 0)
    {
        return nullptr;
    }
    return &mValue;
}
```

- 不具合の修正範囲が狭まる。

```cpp
// before: 判定が逆だった。const / 非 const 、両方を修正する必要がある。
int* find()
{
    if (mValue == 0)
    {
        return &mValue;
    }
    return nullptr;
}
const int* find() const
{
    if (mValue == 0)
    {
        return &mValue;
    }
    return nullptr;
}
```
```cpp
// after: 一か所を修正するだけで済む。const かどうかを除き、どちらも同じ結果を返すことが保証される。
int* find()
{
    return const_cast<int*>(std::as_const(*this).find());
}
const int* find() const
{
    // 一か所を修正すれば解決
    if (mValue == 0)
    {
        return &mValue;
    }
    return nullptr;
}
```

## アンチパターン
- 処理内容が完全同一なのに、`const` / 非 `const` で同じロジックを重複して実装する。

```cpp
// bad: 個別に処理を実装しているため、どちらかを修正したら片方も修正する...といったコストが発生する。
int* find()
{
    if (mValue == 0)
    {
        return nullptr;
    }
    return &mValue;
}
const int* find() const
{
    if (mValue == 0)
    {
        return nullptr;
    }
    return &mValue;
}
```

### 問題点
- 修正や仕様変更の際に、一方を修正しもう一方を修正し忘れると、不具合につながる。
- コードの重複によって、全体が把握しづらくなり、可読性が下がる。
- 2 つの実装が同じ仕様であることを維持しなければならない。

## ベストプラクティス

```cpp
// good: 非 const 関数側で、const 関数を呼び出すようにする。
int* find()
{
    return const_cast<int*>(std::as_const(*this).find());
}
const int* find() const
{
    if (mValue == 0)
    {
        return nullptr;
    }
    return &mValue;
}
```

## 適用時のポイント・注意点

### 仕様変更の容易さ
- 条件を変更する...といった、仕様変更する際に変更箇所が一か所になる。

### 元々 `const` として定義されたオブジェクトを変更すると未定義動作になる
- 「`const_cast` を使えば `const` を解除できる」という誤った覚え方に注意。
- このパターンで `const_cast` が安全な理由は、「呼び出し元が非 `const` オブジェクトであるため、キャストで戻されたポインタ/参照を書き換えても安全」だからである。

```cpp
const int value = 0;

int* p = const_cast<int*>(&value);

*p = 1; // 未定義動作

```

- [const_cast 演算子 (C++ のみ) - IBM Documentation](https://www.ibm.com/docs/ja/i/7.4.0?topic=expressions-const-cast-operator-c-only)

- `const_cast` が安全なのは「元のオブジェクトが非 const」の場合

### `std::as_const()` は C++17 から
- [std::as_const - cpprefjp C++日本語リファレンス](https://cpprefjp.github.io/reference/utility/as_const.html)

### 共通化できるのは「仕様が同じ場合」
- `const` / 非 `const` で内部挙動を変えたい場合は、安易に共通化しない。