//------------------------------------------------------------------------------
//! @file
//! @brief     デルタタイムを表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/DeltaTime.h"
#include "Halloween/Math/TimeConstant.h"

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
constexpr DeltaTime<T>::DeltaTime(const ValueType sec) noexcept
    : mSeconds{sec}
{
    assert(sec >= cZero<ValueType>);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<Arithmetic U>
constexpr DeltaTime<T>::DeltaTime(const MilliSecondUnitTag, const U prev_ts, const U current_ts) noexcept
    : mSeconds{static_cast<ValueType>(current_ts - prev_ts) * cMilliSecondToSecond<ValueType>}
{
    assert(current_ts >= prev_ts);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<Arithmetic U>
constexpr DeltaTime<T>::DeltaTime(const MicroSecondUnitTag, const U prev_ts, const U current_ts) noexcept
    : mSeconds{static_cast<ValueType>(current_ts - prev_ts) * cMicroSecondToSecond<ValueType>}
{
    assert(current_ts >= prev_ts);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<Arithmetic U>
constexpr DeltaTime<T>::DeltaTime(const NanoSecondUnitTag, const U prev_ts, const U current_ts) noexcept
    : mSeconds{static_cast<ValueType>(current_ts - prev_ts) * cNanoSecondToSecond<ValueType>}
{
    assert(current_ts >= prev_ts);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr DeltaTime<T>::DeltaTime(const FrameTimeType prev_ts, const FrameTimeType current_ts) noexcept
    : mSeconds{current_ts.seconds() - prev_ts.seconds()}
{
    assert(current_ts >= prev_ts);
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr DeltaTime<T>::ValueType DeltaTime<T>::seconds() const noexcept
{
    return mSeconds;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr DeltaTime<T>::ValueType DeltaTime<T>::milliSeconds() const noexcept
{
    return mSeconds * cSecondToMilliSecond<ValueType>;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr DeltaTime<T>::ValueType DeltaTime<T>::microSeconds() const noexcept
{
    return mSeconds * cSecondToMicroSecond<ValueType>;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr DeltaTime<T>::ValueType DeltaTime<T>::nanoSeconds() const noexcept
{
    return mSeconds * cSecondToNanoSecond<ValueType>;
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------