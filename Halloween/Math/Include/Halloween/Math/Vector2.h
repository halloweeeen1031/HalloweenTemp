//------------------------------------------------------------------------------
/*! @file
 *  @brief     2 次元空間上の移動量を表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Length.h"

// std
#include <compare>
#include <concepts>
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
private:
    // TODO() 共通定義に移行する
    static constexpr T cZero = static_cast<T>(0);  //!< ゼロ値です。

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief ベクトルの長さの型です。
     */
    using LengthType = Length<ValueType>;

    /*!
    *  @brief スカラーの型です。
    */
    using ScalarType = ValueType;

public:
    /*!
     *  @brief コンストラクタです。
     */
    [[nodiscard]]
    explicit constexpr Vector2() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     */
    [[nodiscard]]
    explicit constexpr Vector2(ValueType x_, ValueType y_) noexcept;

public:
    /*!
    *  @brief  ベクトルの長さを取得します。
    *  @return ベクトルの長さを返します。
    */
    [[nodiscard]]
    constexpr LengthType length() const noexcept;

public:
    /*!
    *  @brief 正規化します。
    */
    constexpr void normalize() noexcept;

public:
    /*!
     *  @brief            三方比較演算子です。
     *  @param [in] other 比較対象です。
     *  @return           比較結果を返します。
     */
    [[nodiscard]]
    auto operator<=>(const Vector2& other) const noexcept = default;

public:
    /*!
     *  @brief        + 演算子です。
     *  @param [in] v 加算する移動量です。
     *  @return       加算結果の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator+(const Vector2& v) const noexcept;

    /*!
     *  @brief        - 演算子です。
     *  @param [in] v 減算する移動量です。
     *  @return       減算結果の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator-(const Vector2& v) const noexcept;

    /*!
     *  @brief        += 演算子です。
     *  @param [in] v 加算する移動量です。
     *  @return       加算結果の自身の参照を返します。
     */
    constexpr Vector2& operator+=(const Vector2& v) noexcept;

    /*!
     *  @brief        -= 演算子です。
     *  @param [in] v 減算する移動量です。
     *  @return       減算結果の自身の参照を返します。
     */
    constexpr Vector2& operator-=(const Vector2& v) noexcept;

public:
    /*!
     *  @brief             * 演算子です。
     *  @param [in] scalar 乗算するスカラーです。
     *  @return            乗算結果の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator*(ScalarType scalar) const noexcept;

    /*!
     *  @brief             / 演算子です。
     *  @param [in] scalar 除算するスカラーです。
     *  @return            除算結果の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator/(ScalarType scalar) const noexcept;

    /*!
     *  @brief             *= 演算子です。
     *  @param [in] scalar 乗算するスカラーです。
     *  @return            乗算結果の自身の参照を返します。
     */
    constexpr Vector2& operator*=(ScalarType scalar) noexcept;

    /*!
     *  @brief             /= 演算子です。
     *  @param [in] scalar 除算するスカラーです。
     *  @return            除算結果の自身の参照を返します。
     */
    constexpr Vector2& operator/=(ScalarType scalar) noexcept;

public:
    /*!
     *  @brief  逆の移動量を取得します。
     *  @return 逆の移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector2 operator-() const noexcept;

public:
    ValueType x = cZero;  //!< X 成分
    ValueType y = cZero;  //!< Y 成分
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
#include "Halloween/Math/Vector2.hpp"