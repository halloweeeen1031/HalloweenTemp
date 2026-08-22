//------------------------------------------------------------------------------
//! @file
//! @brief     スピードを表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/FrameTime.h"
#include "Halloween/Math/Speed.h"
#include "Halloween/Math/SpeedConstant.h"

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
constexpr Speed<T>::Speed(const KilometerPerHourUnitTag, ValueType kmph_) noexcept
    : mMeterPerSecond{kmph_ * cKilometerPerHourToMeterPerSecond<ValueType>}
{
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Speed<T>::Speed(const MeterPerSecondUnitTag, ValueType mps_) noexcept
    : mMeterPerSecond{mps_}
{
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Speed<T>::Speed(const CentimeterPerSecondUnitTag, ValueType cmps_) noexcept
    : mMeterPerSecond{cmps_ * cCentimeterPerSecondToMeterPerSecond<ValueType>}
{
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Speed<T>::ValueType Speed<T>::kmph() const noexcept
{
    return mMeterPerSecond * cMeterPerSecondToKilometerPerHour<ValueType>;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Speed<T>::ValueType Speed<T>::mps() const noexcept
{
    return mMeterPerSecond;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Speed<T>::ValueType Speed<T>::cmps() const noexcept
{
    return mMeterPerSecond * cMeterPerSecondToCentimeterPerSecond<ValueType>;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Speed<T>::ValueType Speed<T>::mpf() const noexcept
{
    return mMeterPerSecond / FrameTime<ValueType>::cBaseFPS;
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (スピードとスカラー)
 */
 //------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Speed<T> Speed<T>::operator*(const ScalarType scalar) const noexcept
{
    Self tmp = (*this);
    {
        tmp *= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Speed<T> Speed<T>::operator/(const ScalarType scalar) const noexcept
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
constexpr Speed<T>& Speed<T>::operator*=(const ScalarType scalar) noexcept
{
    mMeterPerSecond *= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Speed<T>& Speed<T>::operator/=(const ScalarType scalar) noexcept
{
    assert(scalar != cZero<ValueType>);

    mMeterPerSecond /= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------