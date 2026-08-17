//------------------------------------------------------------------------------
//! @file
//! @brief     距離を表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Distance.h"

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
constexpr Distance<T>::Distance(KilometerUnitTag, ValueType km) noexcept
    : mMeter{km * cKmToM<ValueType>}
{
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T>::Distance(MeterUnitTag, ValueType m) noexcept
    : mMeter{m}
{
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T>::Distance(CentimeterUnitTag, ValueType cm) noexcept
    : mMeter{cm * cCmToM<ValueType>}
{
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T>::ValueType Distance<T>::km() const noexcept
{
    return mMeter * cMToKm<ValueType>;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T>::ValueType Distance<T>::m() const noexcept
{
    return mMeter;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T>::ValueType Distance<T>::cm() const noexcept
{
    return mMeter * cMToCm<ValueType>;
}
//------------------------------------------------------------------------------
/*!
 *  演算子群
 */
 //------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T> Distance<T>::operator+() const noexcept
{
    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T> Distance<T>::operator-() const noexcept
{
    return Self(cMeterUnitTag, -mMeter);
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (距離同士)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T> Distance<T>::operator+(const Distance dist) const noexcept
{
    Self tmp = (*this);
    {
        tmp += dist;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T> Distance<T>::operator-(const Distance dist) const noexcept
{
    Self tmp = (*this);
    {
        tmp -= dist;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T>& Distance<T>::operator+=(const Distance dist) noexcept
{
    mMeter += dist.mMeter;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T>& Distance<T>::operator-=(const Distance dist) noexcept
{
    mMeter -= dist.mMeter;

    return (*this);
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (距離とスカラー)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T> Distance<T>::operator*(const ScalarType scalar) const noexcept
{
    Self tmp = (*this);
    {
        tmp *= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T> Distance<T>::operator/(const ScalarType scalar) const noexcept
{
    assert(scalar != cZero<ValueType>);

    Self tmp = (*this);
    {
        tmp /= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T>& Distance<T>::operator*=(const ScalarType scalar) noexcept
{
    mMeter *= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Distance<T>& Distance<T>::operator/=(const ScalarType scalar) noexcept
{
    assert(scalar != cZero<ValueType>);

    mMeter /= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------