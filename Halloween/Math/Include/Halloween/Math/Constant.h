//------------------------------------------------------------------------------
/*! @file
 *  @brief      定数定義です。
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"

// std
#include <limits>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
template<Arithmetic T>
inline constexpr T cZero = static_cast<T>(0); //!< ゼロです。
//------------------------------------------------------------------------------
template<Arithmetic T>
inline constexpr T cOne = static_cast<T>(1); //!< 単位値です。
//------------------------------------------------------------------------------
template<std::floating_point T>
inline constexpr T cEpsilon = std::numeric_limits<T>::epsilon(); //!< イプシロンです。
//------------------------------------------------------------------------------
template<Arithmetic T>
inline constexpr T cSecToMilliSec = static_cast<T>(1'000);
//------------------------------------------------------------------------------
template<Arithmetic T>
inline constexpr T cSecToMicroSec = static_cast<T>(1'000'000);
//------------------------------------------------------------------------------
template<Arithmetic T>
inline constexpr T cSecToNanoSec = static_cast<T>(1'000'000'000);
//------------------------------------------------------------------------------
template<Arithmetic T>
inline constexpr T cMilliSecToSec = cOne<T> / cSecToMilliSec<T>;
//------------------------------------------------------------------------------
template<Arithmetic T>
inline constexpr T cMicroSecToSec = cOne<T> / cSecToMicroSec<T>;
//------------------------------------------------------------------------------
template<Arithmetic T>
inline constexpr T cNanoSecToSec = cOne<T> / cSecToNanoSec<T>;
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------