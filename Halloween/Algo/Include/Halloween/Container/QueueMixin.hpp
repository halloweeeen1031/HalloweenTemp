//------------------------------------------------------------------------------
//! @file
//! @brief     キューの Mixin です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Container/QueueMixin.h"
#include "Halloween/Core/AlgoUtil.h"

// std
#include <limits>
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
bool QueueMixin<T>::hasBuffer() const noexcept
{
    return mBuffer.isAllocated();
}
//------------------------------------------------------------------------------
template<typename T>
bool QueueMixin<T>::isEmpty() const noexcept
{
    return (size() <= 0);
}
//------------------------------------------------------------------------------
template<typename T>
bool QueueMixin<T>::isFull() const noexcept
{
    return hasBuffer() && (size() >= mMaxSize);
}
//------------------------------------------------------------------------------
template<typename T>
QueueMixin<T>::SizeType QueueMixin<T>::size() const noexcept
{
    return mSize;
}
//------------------------------------------------------------------------------
template<typename T>
QueueMixin<T>::ValueType* QueueMixin<T>::front() noexcept
{
    return ALGO_AS_NONCONST(front());
}
//------------------------------------------------------------------------------
template<typename T>
const QueueMixin<T>::ValueType* QueueMixin<T>::front() const noexcept
{
    if (!hasBuffer() || isEmpty())
    {
        // 要素が一つもない
        return nullptr;
    }

    const auto* data = mBuffer.get(getHeadOffset_());
    return reinterpret_cast<const ValueType*>(data);
}
//------------------------------------------------------------------------------
/*!
 *  バッファ確保 / 解放
 */
 //------------------------------------------------------------------------------
template<typename T>
void QueueMixin<T>::allocate(const SizeType max_size) noexcept
{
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

    mMaxSize   = max_size;
    mSize      = 0;
    mHeadIndex = 0;
}
//------------------------------------------------------------------------------
template<typename T>
void QueueMixin<T>::free() noexcept
{
    if (!hasBuffer())
    {
        return;
    }

    // キューに残っている要素を破棄する
    while (!isEmpty())
    {
        dequeue();
    }

    // 生メモリを解放
    mBuffer.free();

    mMaxSize   = 0;
    mSize      = 0;
    mHeadIndex = 0;
}
//------------------------------------------------------------------------------
/*!
 *  要素の追加/取り出し
 */
 //------------------------------------------------------------------------------
template<typename T>
template<typename... Args>
void QueueMixin<T>::enqueue(Args&&... args) noexcept
{
    if (!hasBuffer() || isFull())
    {
        // 空きがない
        return;
    }

    std::construct_at(getFreeBuffer_(), std::forward<Args>(args)...);

    ++mSize;
}
//------------------------------------------------------------------------------
template<typename T>
void QueueMixin<T>::dequeue() noexcept
{
    if (!hasBuffer() || isEmpty())
    {
        // 要素が一つもない
        return;
    }

    // 先頭を後ろにずらす
    std::destroy_at(front());
    mHeadIndex = (mHeadIndex + 1) % mMaxSize;

    --mSize;
}
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群
 */
 //------------------------------------------------------------------------------
template<typename T>
QueueMixin<T>::~QueueMixin() noexcept
{
    free();
}
//------------------------------------------------------------------------------
/*!
 *  バッファのゲッター
 */
//------------------------------------------------------------------------------
template<typename T>
bool QueueMixin<T>::isAllocatable_(const SizeType max_size) const noexcept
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
QueueMixin<T>::ValueType* QueueMixin<T>::getFreeBuffer_() noexcept
{
    if (!hasBuffer() || isFull())
    {
        // 空きがない
        return nullptr;
    }

    auto* buffer = mBuffer.get(getTailOffset_());
    return reinterpret_cast<ValueType*>(buffer);
}
//------------------------------------------------------------------------------
/*!
 *  要素へのアクセス
 */
 //------------------------------------------------------------------------------
template<typename T>
QueueMixin<T>::SizeType QueueMixin<T>::getHeadOffset_() const noexcept
{
    // NOTE() バッファがバイト配列のため、データサイズを考慮して位置をずらす
    return (mHeadIndex * cDataSize);
}
//------------------------------------------------------------------------------
template<typename T>
QueueMixin<T>::SizeType QueueMixin<T>::calcTailIndex_() const noexcept
{
    if (const SizeType diff = (mMaxSize - mHeadIndex); diff <= mSize)
    {
        return (mSize - diff);
    }
    return (mHeadIndex + mSize);
}
//------------------------------------------------------------------------------
template<typename T>
QueueMixin<T>::SizeType QueueMixin<T>::getTailOffset_() const noexcept
{
    const SizeType tail_index = calcTailIndex_();

    // NOTE() バッファがバイト配列のため、データサイズを考慮して位置をずらす
    return (tail_index * cDataSize);
}
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------