//------------------------------------------------------------------------------
//! @file
//! @brief     距離に関する定数定義です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @addtogroup MathMotion 運動
 *  @{
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cKilometerToMeter = static_cast<T>(1'000); //!< km -> m に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cMeterToCentimeter = static_cast<T>(100); //!< m -> cm に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cMeterToKilometer = cOne<T> / cKilometerToMeter<T>; //!< m -> km に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cCentimeterToMeter = cOne<T> / cMeterToCentimeter<T>; //!< cm -> m に変換するための係数です。
//------------------------------------------------------------------------------
/*! 
 *  @} 
 */
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------