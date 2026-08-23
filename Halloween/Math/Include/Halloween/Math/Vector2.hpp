//------------------------------------------------------------------------------
//! @file
//! @brief     2 次元空間上の移動量
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Vector2.h"

// std
#include <cassert>
#include <cmath>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T>::Vector2(const ValueType x_, const ValueType y_) noexcept
    : x{x_}
    , y{y_}
{
}
//------------------------------------------------------------------------------
/*!
 *  ベクトル演算群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T>::LengthType Vector2<T>::length() const noexcept
{
    return Length{std::sqrt((x * x) + (y * y))};
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr void Vector2<T>::normalize() noexcept
{
    (*this) /= length().value();
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (ベクトル同士)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T> Vector2<T>::operator+(const Vector2& v) const noexcept
{
    Self tmp = (*this);
    {
        tmp += v;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T> Vector2<T>::operator-(const Vector2& v) const noexcept
{
    Self tmp = (*this);
    {
        tmp -= v;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T>& Vector2<T>::operator+=(const Vector2& v) noexcept
{
    x += v.x;
    y += v.y;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T>& Vector2<T>::operator-=(const Vector2& v) noexcept
{
    x -= v.x;
    y -= v.y;

    return (*this);
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (ベクトルとスカラー)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T> Vector2<T>::operator*(const ScalarType scalar) const noexcept
{
    Self tmp = (*this);
    {
        tmp *= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T> Vector2<T>::operator/(const ScalarType scalar) const noexcept
{
    assert(scalar != cZero<ValueType>);

    Self tmp = (*this);
    {
        tmp /= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T>& Vector2<T>::operator*=(const ScalarType scalar) noexcept
{
    x *= scalar;
    y *= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T>& Vector2<T>::operator/=(const ScalarType scalar) noexcept
{
    assert(scalar != cZero<ValueType>);

    x /= scalar;
    y /= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
/*!
 *  ベクトル演算子群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector2<T> Vector2<T>::operator-() const noexcept
{
    return Vector2{.x = -x, .y = -y};
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------