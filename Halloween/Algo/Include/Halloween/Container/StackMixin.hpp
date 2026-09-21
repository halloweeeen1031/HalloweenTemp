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

    mSize    = 0;
    mMaxSize = max_size;
    mBuffer  = new (std::nothrow) ValueType[mMaxSize];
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

    mBuffer  = nullptr;
    mMaxSize = 0;
    mSize    = 0;
}
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------