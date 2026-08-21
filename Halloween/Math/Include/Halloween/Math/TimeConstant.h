//------------------------------------------------------------------------------
//! @file
//! @brief     時間に関する定数定義です。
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
 *  @addtogroup MathTime 時間
 *  @{
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cHourToSecond = static_cast<T>(60 * 60); //!< 時間 -> 秒に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cMinuteToSecond = static_cast<T>(60); //!< 分 -> 秒に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cSecondToMilliSecond = static_cast<T>(1'000); //!< 秒 -> ミリ秒に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cSecondToMicroSecond = static_cast<T>(1'000'000); //!< 秒 -> マイクロ秒に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cSecondToNanoSecond = static_cast<T>(1'000'000'000); //!< 秒 -> ナノ秒に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cMilliSecondToSecond = cOne<T> / cSecondToMilliSecond<T>; //!< ミリ秒 -> 秒に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cMicroSecondToSecond = cOne<T> / cSecondToMicroSecond<T>; //!< マイクロ秒 -> 秒に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cNanoSecondToSecond = cOne<T> / cSecondToNanoSecond<T>; //!< ナノ秒 -> 秒に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cSecondToHour = cOne<T> / cHourToSecond<T>; //!< 秒 -> 時間に変換するための係数です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cSecondToMinute = cOne<T> / cMinuteToSecond<T>; //!< 秒 -> 分に変換するための係数です。
//------------------------------------------------------------------------------
/*! 
 *  @} 
 */
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------