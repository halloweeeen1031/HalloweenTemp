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
#include <new>
#include <utility>
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
template<typename T>
constexpr bool StackMixin<T>::hasBuffer() const noexcept
{
    return (mBuffer != nullptr);
}
//------------------------------------------------------------------------------
template<typename T>
constexpr bool StackMixin<T>::isEmpty() const noexcept
{
    return (mSize <= 0);
}
//------------------------------------------------------------------------------
template<typename T>
constexpr bool StackMixin<T>::isFull() const noexcept
{
    return (mSize >= mMaxSize);
}
//------------------------------------------------------------------------------
template<typename T>
StackMixin<T>::ValueType* StackMixin<T>::top() noexcept
{
    if (!hasBuffer() || isEmpty())
    {
        return nullptr;
    }

    return &(mBuffer[mSize - 1]);
}
//------------------------------------------------------------------------------
template<typename T>
const StackMixin<T>::ValueType* StackMixin<T>::top() const noexcept
{
    if (!hasBuffer() || isEmpty())
    {
        return nullptr;
    }

    return &(mBuffer[mSize - 1]);
}
//------------------------------------------------------------------------------
/*!
 *  バッファ確保 / 解放
 */
//------------------------------------------------------------------------------
template<typename T>
void StackMixin<T>::allocate(const SizeType max_size) noexcept
{
    if (hasBuffer() || (max_size <= 0))
    {
        // バッファが確保できない状態のため
        return;
    }

    auto* buffer = new (std::nothrow) ValueType[max_size];
    setBuffer_(buffer, max_size);
}
//------------------------------------------------------------------------------
template<typename T>
void StackMixin<T>::free() noexcept
{
    if (!hasBuffer())
    {
        return;
    }

    delete[] mBuffer;

    setBuffer_(nullptr, 0);
}
//------------------------------------------------------------------------------
/*!
 *  要素の追加/取出し
 */
//------------------------------------------------------------------------------
template<typename T>
void StackMixin<T>::push(const ValueType& value) noexcept
{
    if (!hasBuffer() || isFull())
    {
        return;
    }

    mBuffer[mSize] = value;

    ++mSize;
}
//------------------------------------------------------------------------------
template<typename T>
template<typename... Args>
void StackMixin<T>::push(Args&&... args) noexcept
{
    if (!hasBuffer() || isFull())
    {
        return;
    }

    mBuffer[mSize] = ValueType(std::forward<Args>(args)...);

    ++mSize;
}
//------------------------------------------------------------------------------
template<typename T>
void StackMixin<T>::pop() noexcept
{
    if (!hasBuffer() || isEmpty())
    {
        return;
    }

    --mSize;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<typename T>
void StackMixin<T>::setBuffer_(ValueType* buffer, SizeType max_size) noexcept
{
    mBuffer = buffer;

    mMaxSize = max_size;
    mSize    = 0;
}
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------