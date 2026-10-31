//------------------------------------------------------------------------------
//! @file
//! @brief     スタックの Mixin です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Container/StackMixin.h"
#include "Halloween/Core/AlgoUtil.h"

// std
#include <memory>
#include <utility>
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
template<typename T>
bool StackMixin<T>::hasBuffer() const noexcept
{
    return mBuffer.isAllocated();
}
//------------------------------------------------------------------------------
template<typename T>
bool StackMixin<T>::isEmpty() const noexcept
{
    return (size() <= 0);
}
//------------------------------------------------------------------------------
template<typename T>
bool StackMixin<T>::isFull() const noexcept
{
    return hasBuffer() && (size() >= mMaxSize);
}
//------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::SizeType StackMixin<T>::size() const noexcept
{
    return mSize;
}
//------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::ValueType* StackMixin<T>::top() noexcept
{
    return ALGO_AS_NONCONST(top());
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

    const auto* data = mBuffer.get(getTopOffset_());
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

    if (!isAllocatable_(max_size))
    {
        // バッファが確保できない状態のため
        return;
    }

    // 生メモリを確保
    const SizeType buffer_size = (cDataSize * max_size);
    mBuffer.allocate(buffer_size, cAlignment);

    if (!(mBuffer.isAllocated()))
    {
        // バッファの確保に失敗
        return;
    }

    mMaxSize = max_size;
    mSize    = 0;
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
    mBuffer.free();

    mMaxSize = 0;
    mSize    = 0;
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
 *  コンストラクタ群
 */
 //------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::~StackMixin() noexcept
{
    free();
}
//------------------------------------------------------------------------------
/*!
 *  バッファのゲッター
 */
 //------------------------------------------------------------------------------
template<typename T>
bool StackMixin<T>::isAllocatable_(const SizeType max_size) const noexcept
{
    if (hasBuffer())
    {
        // 既にバッファを割り当てているため
        return false;
    }

    using Limits = std::numeric_limits<SizeType>;

    const bool is_allocatable = (max_size > 0) && (max_size <= (Limits::max() / cDataSize));
    return is_allocatable;
}
//------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::ValueType* StackMixin<T>::getFreeBuffer_() noexcept
{
    if (!hasBuffer() || isFull())
    {
        // 空きがない
        return nullptr;
    }

    auto* buffer = mBuffer.get(size() * cDataSize);
    return reinterpret_cast<ValueType*>(buffer);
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