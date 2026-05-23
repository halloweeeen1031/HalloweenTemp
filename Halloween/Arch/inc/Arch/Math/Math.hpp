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
template<Arithmetics T>
constexpr bool Math<T>::isEqual(T a, T b, T e) noexcept
{
    // NOTE() Unity の Mathf::Approximately を参考に実装
    // https://github.com/Unity-Technologies/UnityCsReference/blob/master/Runtime/Export/Math/Mathf.cs
    if constexpr (std::is_floating_point_v<T>)
    {
        return std::abs(a - b) <= 
            std::max(e * std::max(std::abs(a), std::abs(b)), // 相対誤差
                     e);                                     // 絶対誤差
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
} // namespace halloween::math
//------------------------------------------------------------------------------