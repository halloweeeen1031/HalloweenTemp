//------------------------------------------------------------------------------
//! @file
//! @brief     2 次元空間上の方向を表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/Direction2.h"
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  静的メンバ関数群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Direction2<T> Direction2<T>::Up() noexcept
{
    return Self{cZero<ValueType>, cOne<ValueType>};
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Direction2<T> Direction2<T>::Down() noexcept
{
    return -(Up());
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Direction2<T> Direction2<T>::Right() noexcept
{
    return Self{cOne<ValueType>, cZero<ValueType>};
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Direction2<T> Direction2<T>::Left() noexcept
{
    return -(Right());
}
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Direction2<T>::Direction2(const ValueType x, const ValueType y) noexcept
    : mValue{x, y}
{
    mValue.normalize();
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Direction2<T>::Direction2(const VectorType& value_) noexcept
    : mValue{value_}
{
    mValue.normalize();
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Direction2<T>::Direction2(const PositionType& from, const PositionType& to) noexcept
    : mValue{(to.x - from.x), (to.y - from.y)}
{
    mValue.normalize();
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr const Direction2<T>::VectorType& Direction2<T>::value() const noexcept
{
    return mValue;
}
//------------------------------------------------------------------------------
/*!
 *  演算子群
 */
 //------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Direction2<T> Direction2<T>::operator+() const noexcept
{
    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Direction2<T> Direction2<T>::operator-() const noexcept
{
    return Self{-mValue};
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------