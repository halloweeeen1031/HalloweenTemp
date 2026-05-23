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
        return std::abs(a - b) <= 
            max(e * max(std::abs(a), std::abs(b)), // 相対誤差
                e);                                // 絶対誤差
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
        return std::abs(value) <= e;
    }
    else
    {
        return value == cZero;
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