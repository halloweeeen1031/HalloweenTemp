//------------------------------------------------------------------------------
/*! @file
*  @brief     4 成分の 3 次元ベクトルを表すクラスです。
*  @author    Halloween
*  @copyright (C) Halloween
*/
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Vector4.h"

// std
#include <cmath>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  ベクトル演算群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T> Vector4<T>::Cross(const Vector4& p_0, const Vector4& p_1, const Vector4& p_2) noexcept
{
    // 座標からベクトルを作成
    const Vector4 v0 = (p_1 - p_0);
    const Vector4 v1 = (p_2 - p_1);

    return v0.cross(v1);
}
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T>::Vector4(const ValueType x_, const ValueType y_, const ValueType z_, const ValueType w_) noexcept
    : x{x_}
    , y{y_}
    , z{z_}
    , w{w_}
{}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T>::Vector4(const PositionTag, const ValueType x_, const ValueType y_, const ValueType z_) noexcept
    : Self(x_, y_, z_, cOne)
{}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T>::Vector4(const VectorTag, const ValueType x_, const ValueType y_, const ValueType z_) noexcept
    : Self(x_, y_, z_, cZero)
{}
//------------------------------------------------------------------------------
/*!
 *  ベクトル演算群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T>::LengthType Vector4<T>::length() const noexcept
{
    const LengthType len{std::sqrt((x * x) + (y * y) + (z * z) + (w * w))};
    return len;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr void Vector4<T>::normalize() noexcept
{
    const LengthType len = length();

    (*this) /= len.value();
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T>::ValueType Vector4<T>::dot(const Vector4& v) const noexcept
{
    const ValueType d = ((x * v.x) + (y * v.y) + (z * v.z) + (w * v.w));
    return d;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T> Vector4<T>::cross(const Vector4& v) const noexcept
{
    const Vector4 c
    {
        cVectorTag,
        ((y * v.z) - (z * v.y)),
        ((z * v.x) - (x * v.z)),
        ((x * v.y) - (y * v.x))
    };
    return c;
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (ベクトル同士)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T> Vector4<T>::operator+(const Vector4& v) const noexcept
{
    Self tmp = (*this);
    {
        tmp += v;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T> Vector4<T>::operator-(const Vector4& v) const noexcept
{
    Self tmp = (*this);
    {
        tmp -= v;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T>& Vector4<T>::operator+=(const Vector4& v) noexcept
{
    x += v.x;
    y += v.y;
    z += v.z;
    w += v.w;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T>& Vector4<T>::operator-=(const Vector4& v) noexcept
{
    x -= v.x;
    y -= v.y;
    z -= v.z;
    w -= v.w;

    return (*this;)
}
//------------------------------------------------------------------------------
/*!
 *  演算群 (ベクトルとスカラー)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T> Vector4<T>::operator*(const ValueType scalar) const noexcept
{
    Self tmp = (*this);
    {
        tmp *= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T> Vector4<T>::operator/(const ValueType scalar) const noexcept
{
    Self tmp = (*this);
    {
        tmp /= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T>& Vector4<T>::operator*=(const ValueType scalar) noexcept
{
    x *= scalar;
    y *= scalar;
    z *= scalar;
    w *= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Vector4<T>& Vector4<T>::operator/=(const ValueType scalar) noexcept
{
    x /= scalar;
    y /= scalar;
    z /= scalar;
    w /= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------