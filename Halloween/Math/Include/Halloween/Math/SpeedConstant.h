//------------------------------------------------------------------------------
//! @file
//! @brief     速度に関する定数定義です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/DistanceConstant.h"
#include "Halloween/Math/TimeConstant.h"
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @addtogroup MathMotion 運動
 *  @{
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cMeterPerSecondToKilometerPerHour = cHourToSecond<T> / cKilometerToMeter<T>; //!< m/s -> km/h に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cMeterPerSecondToCentimeterPerSecond = cMeterToCentimeter<T>; //!< m/s -> cm/s に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cKilometerPerHourToMeterPerSecond = cKilometerToMeter<T> / cHourToSecond<T>; //!< km/h -> m/s に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cCentimeterPerSecondToMeterPerSecond = cCentimeterToMeter<T>; //!< cm/s -> m/s に変換するための係数です。
//------------------------------------------------------------------------------
/*! 
 *  @} 
 */
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------