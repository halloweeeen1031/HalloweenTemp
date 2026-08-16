//------------------------------------------------------------------------------
//! @file
//! @brief     フレームを表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Frame.h"

// std
#include <cassert>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群 
 */
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T>::Frame(const ValueType frame) noexcept
    : mValue{frame}
{
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T>::ValueType Frame<T>::value() const noexcept
{
    return mValue;
}
//------------------------------------------------------------------------------
template<std::integral T>
constexpr bool Frame<T>::isZero() const noexcept
{
    return (mValue == cZero<ValueType>);
}
//------------------------------------------------------------------------------
/*!
 *  演算子群
 */
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T> Frame<T>::operator+() const noexcept
{
    return (*this);
}
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T> Frame<T>::operator-() const noexcept
{
    return Self(-mValue);
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (フレーム数同士)
 */
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T> Frame<T>::operator+(const Frame f) const noexcept
{
    Self tmp = (*this);
    {
        tmp += f;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T> Frame<T>::operator-(const Frame f) const noexcept
{
    Self tmp = (*this);
    {
        tmp -= f;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T>& Frame<T>::operator+=(const Frame f) noexcept
{
    mValue += f.mValue;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T>& Frame<T>::operator-=(const Frame f) noexcept
{
    mValue -= f.mValue;

    return (*this);
}
//------------------------------------------------------------------------------
/*!
*  演算子群 (フレーム数とスカラー)
*/
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T> Frame<T>::operator*(const ScalarType scalar) const noexcept
{
    Self tmp = (*this);
    {
        tmp *= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T> Frame<T>::operator/(const ScalarType scalar) const noexcept
{
    assert(scalar != cZero<ValueType>);

    Self tmp = (*this);
    {
        tmp /= scalar;
    }
    return tmp;
}
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T>& Frame<T>::operator*=(const ScalarType scalar) noexcept
{
    mValue *= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
template<std::integral T>
constexpr Frame<T>& Frame<T>::operator/=(const ScalarType scalar) noexcept
{
    assert(scalar != cZero<ValueType>);

    mValue /= scalar;

    return (*this);
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------