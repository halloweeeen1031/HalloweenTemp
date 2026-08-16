//------------------------------------------------------------------------------
//! @file
//! @brief     位置、回転、スケールを扱うクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Quaternion.h"

// std
#include <cmath>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Quaternion<T>::Quaternion(const AxisType& axis, ValueType rad) noexcept
{
    const ValueType sin = std::sin(rad * cHalf);
    const ValueType cos = std::cos(rad * cHalf);

    x = axis.x * sin;
    y = axis.y * sin;
    z = axis.z * sin;
    w = cos;
}
//------------------------------------------------------------------------------
/*!
 *  操作群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Quaternion<T>::LengthType Quaternion<T>::length() const noexcept
{
    const LengthType len{std::sqrt(lengthSquared().value())};
    return len;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Quaternion<T>::LengthType Quaternion<T>::lengthSquared() const noexcept
{
    const LengthType len{(x * x) + (y * y) + (z * z) + (w * w)};
    return len;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr std::optional<Quaternion<T>> Quaternion<T>::inverse() const noexcept
{
    const auto len = lengthSquared();
    if (len.value() == cZero<ValueType>)
    {
        return std::nullopt;
    }

    Self tmp = (*this);
    {
        const ValueType inv = (cOne<ValueType> / len.value());

        tmp.x *= -inv;
        tmp.y *= -inv;
        tmp.z *= -inv;
        tmp.w *= inv;
    }
    return tmp;
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (クォータニオン同士)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Quaternion<T> Quaternion<T>::operator*(const Quaternion& q) const noexcept
{
    Self tmp = (*this);
    {
        tmp *= q;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Quaternion<T>& Quaternion<T>::operator*=(const Quaternion& q) noexcept
{
    // NOTE() 計算しやすいようにベクトルに変換
    const VectorType v_0{cVectorTag, x, y, z};
    const VectorType v_1{cVectorTag, q.x, q.y, q.z};

    const VectorType c = v_0.cross(v_1);
    const ValueType  d = v_0.dot(v_1);

    x = ((v_0.x * q.w) + (w * v_1.x) + c.x);
    y = ((v_0.y * q.w) + (w * v_1.y) + c.y);
    z = ((v_0.z * q.w) + (w * v_1.z) + c.z);
    w = ((w * q.w) - d);

    return (*this);
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------