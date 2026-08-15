//------------------------------------------------------------------------------
/*! @file
 *  @brief     デルタタイムを表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/DeltaTime.h"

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
    : mValue{sec}
{
    assert(sec >= cZero<ValueType>);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<Arithmetic U>
constexpr DeltaTime<T>::DeltaTime(const MilliSecondUnitTag, const U prev_ts, const U current_ts) noexcept
    : mValue{static_cast<ValueType>(current_ts - prev_ts) * cMilliSecToSec<ValueType>}
{
    assert(current_ts >= prev_ts);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<Arithmetic U>
constexpr DeltaTime<T>::DeltaTime(const MicroSecondUnitTag, const U prev_ts, const U current_ts) noexcept
    : mValue{static_cast<ValueType>(current_ts - prev_ts) * cMicroSecToSec<ValueType>}
{
    assert(current_ts >= prev_ts);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
template<Arithmetic U>
constexpr DeltaTime<T>::DeltaTime(const NanoSecondUnitTag, const U prev_ts, const U current_ts) noexcept
    : mValue{static_cast<ValueType>(current_ts - prev_ts) * cNanoSecToSec<ValueType>}
{
    assert(current_ts >= prev_ts);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr DeltaTime<T>::DeltaTime(const FrameTimeType prev_ts, const FrameTimeType current_ts) noexcept
    : mValue{current_ts.seconds() - prev_ts.seconds()}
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
    return mValue;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr DeltaTime<T>::ValueType DeltaTime<T>::milliSeconds() const noexcept
{
    return mValue * cSecToMilliSec<ValueType>;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr DeltaTime<T>::ValueType DeltaTime<T>::microSeconds() const noexcept
{
    return mValue * cSecToMicroSec<ValueType>;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr DeltaTime<T>::ValueType DeltaTime<T>::nanoSeconds() const noexcept
{
    return mValue * cSecToNanoSec<ValueType>;
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------