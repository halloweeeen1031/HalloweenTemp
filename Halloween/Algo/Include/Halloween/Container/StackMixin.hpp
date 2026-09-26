//------------------------------------------------------------------------------
//! @file
//! @brief     スタックの Mixin です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Container/StackMixin.h"

// std
#include <memory>
#include <new>
#include <utility>
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::~StackMixin() noexcept
{
    free();
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
template<typename T>
bool StackMixin<T>::hasBuffer() const noexcept
{
    return (mBuffer != nullptr);
}
//------------------------------------------------------------------------------
template<typename T>
bool StackMixin<T>::isEmpty() const noexcept
{
    return (mSize <= 0);
}
//------------------------------------------------------------------------------
template<typename T>
bool StackMixin<T>::isFull() const noexcept
{
    return (mSize >= mMaxSize);
}
//------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::ValueType* StackMixin<T>::top() noexcept
{
    if (!hasBuffer() || isEmpty())
    {
        // 要素が一つもない
        return nullptr;
    }

    auto* data = &(mBuffer[getTopOffset_()]);
    return reinterpret_cast<ValueType*>(data);
}
//------------------------------------------------------------------------------
template<typename T>
const StackMixin<T>::ValueType* StackMixin<T>::top() const noexcept
{
    if (!hasBuffer() || isEmpty())
    {
        // 要素が一つもない
        return nullptr;
    }

    const auto* data = &(mBuffer[getTopOffset_()]);
    return reinterpret_cast<const ValueType*>(data);
}
//------------------------------------------------------------------------------
/*!
 *  バッファ確保 / 解放
 */
//------------------------------------------------------------------------------
template<typename T>
void StackMixin<T>::allocate(const SizeType max_size) noexcept
{
    // ::operator new[] - cpprefjp C++日本語リファレンス
    // https://cpprefjp.github.io/reference/new/op_new[].html

    if (hasBuffer() || (max_size <= 0))
    {
        // バッファが確保できない状態のため
        return;
    }

    // 生メモリを確保
    const SizeType buffer_size = (cDataSize * max_size);
    auto*          buffer      = ::operator new [](buffer_size, cAlignment, std::nothrow);

    setBuffer_(static_cast<Buffer>(buffer), max_size);
}
//------------------------------------------------------------------------------
template<typename T>
void StackMixin<T>::free() noexcept
{
    // ::operator delete[] - cpprefjp C++日本語リファレンス
    // https://cpprefjp.github.io/reference/new/op_delete[].html

    if (!hasBuffer())
    {
        return;
    }

    // スタックに残っている要素を破棄する
    while (!isEmpty())
    {
        pop();
    }

    // 生メモリを解放
    const SizeType buffer_size = (cDataSize * mMaxSize);
    ::operator delete[](mBuffer, buffer_size, cAlignment);

    setBuffer_(nullptr, 0);
}
//------------------------------------------------------------------------------
/*!
 *  要素の追加/取出し
 */
//------------------------------------------------------------------------------
template<typename T>
template<typename... Args>
void StackMixin<T>::push(Args&&... args) noexcept
{
    if (!hasBuffer() || isFull())
    {
        // 空きがない
        return;
    }

    // std::construct_at - cpprefjp C++日本語リファレンス
    // https://cpprefjp.github.io/reference/memory/construct_at.html

    std::construct_at(getFreeBuffer_(), std::forward<Args>(args)...);

    ++mSize;
}
//------------------------------------------------------------------------------
template<typename T>
void StackMixin<T>::pop() noexcept
{
    if (!hasBuffer() || isEmpty())
    {
        // 要素が一つもない
        return;
    }

    // std::destroy_at - cpprefjp C++日本語リファレンス
    // https://cpprefjp.github.io/reference/memory/destroy_at.html

    std::destroy_at(top());

    --mSize;
}
//------------------------------------------------------------------------------
/*!
 *  バッファのゲッター/セッター
 */
//------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::ValueType* StackMixin<T>::getFreeBuffer_() noexcept
{
    if (!hasBuffer() || isFull())
    {
        // 空きがない
        return nullptr;
    }

    auto* buffer = &(mBuffer[mSize * cDataSize]);
    return reinterpret_cast<ValueType*>(buffer);
}
//------------------------------------------------------------------------------
template<typename T>
void StackMixin<T>::setBuffer_(const Buffer buffer, const SizeType max_size) noexcept
{
    mBuffer = buffer;

    mMaxSize = max_size;
    mSize    = 0;
}
//------------------------------------------------------------------------------
/*!
 *  一番最後に追加された要素へのアクセス
 */
//------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::SizeType StackMixin<T>::getTopIndex_() const noexcept
{
    return (mSize - 1);
}
//------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::SizeType StackMixin<T>::getTopOffset_() const noexcept
{
    // NOTE() バッファがバイト配列のため、データサイズを考慮して位置をずらす
    return (getTopIndex_() * cDataSize);
}
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------