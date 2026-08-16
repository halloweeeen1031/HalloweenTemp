//------------------------------------------------------------------------------
//! @file
//! @brief     長さを表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Length.h"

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
constexpr Length<T>::Length(const ValueType value_) noexcept
    : mValue{value_}
{
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Length<T>::ValueType Length<T>::value() const noexcept
{
    return mValue;
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (ベクトル同士)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Length<T> Length<T>::operator+(const Length len) const noexcept
{
    Self tmp = (*this);
    {
        tmp += len;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Length<T> Length<T>::operator-(const Length len) const noexcept
{
    Self tmp = (*this;);
    {
        tmp -= len;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Length<T>& Length<T>::operator+=(const Length len) noexcept
{
    mValue += len.mValue;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Length<T>& Length<T>::operator-=(const Length len) noexcept
{
    mValue -= len.mValue;

    return (*this);
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (ベクトルとスカラー)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Length<T> Length<T>::operator*(const ScalarType scalar) const noexcept
{
    Self tmp = (*this);
    {
        tmp *= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Length<T> Length<T>::operator/(const ScalarType scalar) const noexcept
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
constexpr Length<T>& Length<T>::operator*=(const ScalarType scalar) noexcept
{
    mValue *= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Length<T>& Length<T>::operator/=(const ScalarType scalar) noexcept
{
    assert(scalar != cZero<ValueType>);

    mValue /= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------