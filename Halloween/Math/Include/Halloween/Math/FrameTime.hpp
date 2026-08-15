//------------------------------------------------------------------------------
/*! @file
 *  @brief     フレーム時間を表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/FrameTime.h"

// std
#include <cassert>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群 
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr FrameTime<T>::FrameTime(const SecondUnitTag, const ValueType sec) noexcept
    : mValue{sec}
{
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr FrameTime<T>::FrameTime(const U fps) noexcept
    : mValue{cOne<ValueType> / static_cast<ValueType>(fps)}
{
    assert(fps > 0);
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr FrameTime<T>::ValueType FrameTime<T>::seconds() const noexcept
{
    return mValue;
}
//------------------------------------------------------------------------------
/*!
 *  演算子群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr FrameTime<T> FrameTime<T>::operator+() const noexcept
{
    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr FrameTime<T> FrameTime<T>::operator-() const noexcept
{
    return Self(cSecondUnitTag, -mValue);
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (フレーム時間同士)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr FrameTime<T> FrameTime<T>::operator+(const FrameTime t) const noexcept
{
    Self tmp = (*this);
    {
        tmp += t;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr FrameTime<T> FrameTime<T>::operator-(const FrameTime t) const noexcept
{
    Self tmp = (*this);
    {
        tmp -= t;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr FrameTime<T>& FrameTime<T>::operator+=(const FrameTime t) noexcept
{
    mValue += t.mValue;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr FrameTime<T>& FrameTime<T>::operator-=(const FrameTime t) noexcept
{
    mValue -= t.mValue;

    return (*this);
}
//------------------------------------------------------------------------------
/*!
 *   演算子群 (フレーム時間とフレーム数)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
template<std::integral U>
constexpr FrameTime<T>::ValueType FrameTime<T>::operator*(const Frame<U> f) const noexcept
{
    // NOTE() 1 F あたりの秒数 * フレーム数
    return seconds() * static_cast<ValueType>(f.value());
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------