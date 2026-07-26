//------------------------------------------------------------------------------
/*! @file
 *  @brief     2 次元空間上の移動量
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Length.h"

// std
#include <cmath>
#include <concepts>
#include <compare>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief    2 次元空間上の移動量を表します。
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
struct Vector2 final
{
public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief ベクトルの長さの型です。
     */
    using Length = math::Length<ValueType>;

public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr Vector2() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr Vector2(ValueType x_, ValueType y_) noexcept
        : x{x_}
        , y{y_}
    {}

public:
    /*!
     *  @brief            三方比較演算子です。
     *  @param [in] other 比較対象です。
     *  @return           比較結果を返します。
     */
    auto operator<=>(const Vector2& other) const noexcept = default;

public:
    /*!
     *  @brief      + 演算子です。
     *  @param [in] other 移動量
     *  @return     加算結果の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator+(const Vector2& other) const noexcept
    {
        Vector2 ret = *this;
        ret += other;
        return ret;
    }

    /*!
     *  @brief      - 演算子です。
     *  @param [in] other 移動量
     *  @return     減算結果の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator-(const Vector2& other) const noexcept
    {
        Vector2 ret = *this;
        ret -= other;
        return ret;
    }

    /*!
     *  @brief      += 演算子です。
     *  @param [in] other 移動量
     *  @return     加算結果の自身の参照を返します。
     */
    constexpr Vector2& operator+=(const Vector2& other) noexcept
    {
        x += other.x;
        y += other.y;
        return *this;
    }

    /*!
     *  @brief      -= 演算子です。
     *  @param [in] other 移動量
     *  @return     減算結果の自身の参照を返します。
     */
    constexpr Vector2& operator-=(const Vector2& other) noexcept
    {
        x -= other.x;
        y -= other.y;
        return *this;
    }

public:
    /*!
     *  @brief      * 演算子です。
     *  @param [in] scalar スカラー
     *  @return     乗算結果の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator*(ValueType scalar) const noexcept
    {
        Vector2 ret = *this;
        ret *= scalar;
        return ret;
    }

    /*!
     *  @brief      / 演算子です。
     *  @param [in] scalar スカラー
     *  @return     除算結果の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator/(ValueType scalar) const noexcept
    {
        Vector2 ret = *this;
        ret /= scalar;
        return ret;
    }

    /*!
     *  @brief      *= 演算子です。
     *  @param [in] scalar スカラー
     *  @return     乗算結果の自身の参照を返します。
     */
    constexpr Vector2& operator*=(ValueType scalar) noexcept
    {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    /*!
     *  @brief      /= 演算子です。
     *  @param [in] scalar スカラー
     *  @return     除算結果の自身の参照を返します。
     */
    constexpr Vector2& operator/=(ValueType scalar) noexcept
    {
        x /= scalar;
        y /= scalar;
        return *this;
    }

public:
    /*!
     *  @brief  逆の移動量を取得します。
     *  @return 逆の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator-() const noexcept
    {
        return {.x = -x, .y = -y};
    }

public:
    /*!
     *  @brief  ベクトルの長さを取得します。
     *  @return ベクトルの長さを返します。
     */
    [[nodiscard]]
    constexpr Length length() const noexcept
    {
        return Length{std::sqrt((x * x) + (y * y))};
    }

public:
    /*!
     *  @brief 正規化します。
     */
    void normalize() noexcept
    {
        *this /= length().value;
    }

public:
    ValueType x = static_cast<ValueType>(0);  //!< X 成分
    ValueType y = static_cast<ValueType>(0);  //!< Y 成分
};
//------------------------------------------------------------------------------
/*!
 *  @brief エイリアス
 */
//------------------------------------------------------------------------------
using Vector2f  = Vector2<float>;
using Vector2d  = Vector2<double>;
using Vector2ld = Vector2<long double>;
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------