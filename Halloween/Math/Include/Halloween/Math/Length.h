//------------------------------------------------------------------------------
/*! @file
 *  @brief     長さを表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// std
#include <compare>
#include <concepts>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief    長さを表します。
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
struct Length final
{
public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief スカラーの型です。
     */
    using ScalarType = ValueType;

public:
    /*!
     *  @brief コンストラクタです。
     */
    [[nodiscard]]
    explicit constexpr Length() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     */
    [[nodiscard]]
    explicit constexpr Length(ValueType value_) noexcept;

public:
    /*!
    *  @brief  値を取得します。
    *  @return 値を返します。
    */
    [[nodiscard]]
    constexpr ValueType value() const noexcept;

public:
    /*!
     *  @brief            三方比較演算子です。
     *  @param [in] other 比較対象です。
     *  @return           比較結果を返します。
     */
    [[nodiscard]]
    auto operator<=>(const Length& other) const noexcept = default;

public:
    /*!
     *  @brief          + 演算子です。
     *  @param [in] len 加算する長さです。
     *  @return         加算結果の長さを返します。
     */
    [[nodiscard]]
    constexpr Length operator+(Length len) const noexcept;

    /*!
     *  @brief          - 演算子です。
     *  @param [in] len 減算する長さです。
     *  @return         減算結果の長さを返します。
     */
    [[nodiscard]]
    constexpr Length operator-(Length len) const noexcept;

    /*!
     *  @brief          += 演算子です。
     *  @param [in] len 加算する長さです。
     *  @return         加算結果の自身の参照を返します。
     */
    constexpr Length& operator+=(Length len) noexcept;

    /*!
     *  @brief          -= 演算子です。
     *  @param [in] len 減算する長さです。
     *  @return         減算結果の自身の参照を返します。
     */
    constexpr Length& operator-=(Length len) noexcept;

public:
    /*!
     *  @brief             * 演算子です。
     *  @param [in] scalar 乗算するスカラーです。
     *  @return            乗算結果の長さを返します。
     */
    [[nodiscard]]
    constexpr Length operator*(ScalarType scalar) const noexcept;

    /*!
     *  @brief             / 演算子です。
     *  @param [in] scalar 除算するスカラーです。
     *  @return            除算結果の長さを返します。
     */
    [[nodiscard]]
    constexpr Length operator/(ScalarType scalar) const noexcept;

    /*!
     *  @brief             *= 演算子です。
     *  @param [in] scalar 乗算するスカラーです。
     *  @return            乗算結果の長さの参照を返します。
     */
    constexpr Length& operator*=(ScalarType scalar) noexcept;

    /*!
     *  @brief             /= 演算子です。
     *  @param [in] scalar 除算するスカラーです。
     *  @return            除算結果の長さの参照を返します。
     */
    constexpr Length& operator/=(ScalarType scalar) noexcept;

private:
    // TODO() 共通定義に移行する
    static constexpr T cZero = static_cast<T>(0);  //!< ゼロ値です。

private:
    T mValue = cZero; //!< 値
};
//------------------------------------------------------------------------------
/*!
 *  @brief エイリアス
 */
//------------------------------------------------------------------------------
using Lengthf  = Length<float>;
using Lengthd  = Length<double>;
using Lengthld = Length<long double>;
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/Length.hpp"