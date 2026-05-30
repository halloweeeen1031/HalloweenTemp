//------------------------------------------------------------------------------
/*! @file
 *  @brief      算術共通処理
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Math.h"

// std
#include <cmath>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  比較
 */
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr bool Math<T>::isEqual(T a, T b, T e) noexcept
{
    // NOTE() Unity の Mathf::Approximately を参考に実装
    // https://github.com/Unity-Technologies/UnityCsReference/blob/master/Runtime/Export/Math/Mathf.cs
    if constexpr (std::is_floating_point_v<T>)
    {
        // 差分　<= max(相対誤差、絶対誤差)
        return abs(a - b) <= max(e * max(abs(a), abs(b)), e);
    }
    else
    {
        return a == b;
    }
}
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr bool Math<T>::isZero(T value, T e) noexcept
{
    if constexpr (std::is_floating_point_v<T>)
    {
        return abs(value) <= e;
    }
    else
    {
        return value == cZero;
    }
}
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr bool Math<T>::isNaN(T value) noexcept
{
    if constexpr (std::integral<T>)
    {
        return false;
    }
    else if consteval
    {
        return value != value;
    }
    else
    {
        return std::isnan(value);
    }
}
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr bool Math<T>::isInfinity(T value) noexcept
{
    if constexpr (std::integral<T>)
    {
        return false;
    }
    else if consteval
    {
        constexpr auto infinity = std::numeric_limits<T>::infinity();
        return (value == infinity) || (value == -infinity);
    }
    else
    {
        return std::isinf(value);
    }
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr T Math<T>::max(T a, T b) noexcept
{
    // NOTE() std::max() をラッピングするか検討
    return a > b ? a : b;
}
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr T Math<T>::min(T a, T b) noexcept
{
    // NOTE() std::min() をラッピングするか検討
    return a < b ? a : b;
}
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr T Math<T>::abs(T value) noexcept
{
    // NOTE() std::abs() をラッピングするか検討
    return value < cZero ? -value : value;
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------