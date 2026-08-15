//------------------------------------------------------------------------------
/*! @file
 *  @brief     フレームカウンタを表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/FrameCounter.h"

// std
#include <cmath>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群 
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr FrameCounter<T>::FrameCounter(const Frame<U> f) noexcept
    : mCount{static_cast<ValueType>(f.value())}
{
}
//------------------------------------------------------------------------------
/*!
 *  カウント更新群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr void FrameCounter<T>::reset() noexcept
{
    mCount = cZero<ValueType>;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr void FrameCounter<T>::set(const Frame<U> f) noexcept
{
    mCount = static_cast<ValueType>(f.value());
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr void FrameCounter<T>::add(const Frame<U> f) noexcept
{
    mCount += static_cast<ValueType>(f.value());
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr void FrameCounter<T>::sub(const Frame<U> f) noexcept
{
    mCount -= static_cast<ValueType>(f.value());
}
//------------------------------------------------------------------------------
/*!
 *  フレームの状態判定群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr bool FrameCounter<T>::isZero() const noexcept
{
    return std::abs(mCount) <= cEpsilon<ValueType>;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr bool FrameCounter<T>::isGreaterThan(const Frame<U> f) const noexcept
{
    return mCount > static_cast<ValueType>(f.value());
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr bool FrameCounter<T>::isLessThan(const Frame<U> f) const noexcept
{
    return mCount < static_cast<ValueType>(f.value());
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr bool FrameCounter<T>::isGreaterThanOrEqualTo(const Frame<U> f) const noexcept
{
    return mCount >= static_cast<ValueType>(f.value());
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr bool FrameCounter<T>::isLessThanOrEqualTo(const Frame<U> f) const noexcept
{
    return mCount <= static_cast<ValueType>(f.value());
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------