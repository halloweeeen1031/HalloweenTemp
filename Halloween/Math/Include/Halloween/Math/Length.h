//------------------------------------------------------------------------------
/*! @file
 *  @brief     長さ
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// std
#include <cmath>
#include <concepts>
#include <compare>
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
private:
    //! エイリアス
    using Self = Length;

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

public:
    /*!
     *  @brief ゼロです。
     */
    static constexpr Self cZero{};

public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr Length() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr Length(ValueType value_) noexcept
        : value{value_}
    {}

public:
    /*!
     *  @brief            三方比較演算子です。
     *  @param [in] other 比較対象です。
     *  @return           比較結果を返します。
     */
    auto <=> (const Self& other) const noexcept = default;

public:
    /*!
     *  @brief      + 演算子です。
     *  @param [in] other 長さ
     *  @return     加算結果の長さを返します。
     */
    [[nodiscard]]
    constexpr Self operator+(const Self& other) const noexcept
    {
        Self ret = *this;
        ret += other;
        return ret;
    }

    /*!
     *  @brief      - 演算子です。
     *  @param [in] other 長さ
     *  @return     減算結果の長さを返します。
     */
    [[nodiscard]]
    constexpr Self operator-(const Self& other) const noexcept
    {
        Self ret = *this;
        ret -= other;
        return ret;
    }

    /*!
     *  @brief      += 演算子です。
     *  @param [in] other 長さ
     *  @return     加算結果の自身の参照を返します。
     */
    constexpr Self& operator+=(const Self& other) noexcept
    {
        value += other.value;
        return *this;
    }

    /*!
     *  @brief      -= 演算子です。
     *  @param [in] other 長さ
     *  @return     減算結果の自身の参照を返します。
     */
    constexpr Self& operator-=(const Self& other) noexcept
    {
        value -= other.value;
        return *this;
    }

public:
    /*!
     *  @brief      * 演算子です。
     *  @param [in] scalar スカラー
     *  @return     乗算結果の長さを返します。
     */
    [[nodiscard]]
    constexpr Self operator*(ValueType scalar) const noexcept
    {
        Self ret = *this;
        ret *= scalar;
        return ret;
    }

    /*!
     *  @brief      / 演算子です。
     *  @param [in] scalar スカラー
     *  @return     除算結果の長さを返します。
     */
    [[nodiscard]]
    constexpr Self operator/(ValueType scalar) const noexcept
    {
        Self ret = *this;
        ret /= scalar;
        return ret;
    }

    /*!
     *  @brief      *= 演算子です。
     *  @param [in] scalar スカラー
     *  @return     乗算結果の長さの参照を返します。
     */
    constexpr Self& operator*=(ValueType scalar) noexcept
    {
        value *= scalar;
        return *this;
    }

    /*!
     *  @brief      /= 演算子です。
     *  @param [in] scalar スカラー
     *  @return     除算結果の長さの参照を返します。
     */
    constexpr Self& operator/=(ValueType scalar) noexcept
    {
        value /= scalar;
        return *this;
    }

public:
    ValueType value = static_cast<ValueType>(0);  //!< 長さ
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