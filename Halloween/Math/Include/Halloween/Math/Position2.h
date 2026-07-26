//------------------------------------------------------------------------------
/*! @file
 *  @brief     2 次元空間上の位置
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Vector2.h"

// std
#include <concepts>
#include <compare>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief    2 次元空間上の位置を表します。
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
struct Position2 final
{
private:
    //! エイリアス
    using Self = Position2;

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief 移動量の型です。
     */
    using Vector = Vector2<ValueType>;

public:
    /*!
     *  @brief 原点 (x: 0, y: 0) です。
     */
    static constexpr Self cZero{};

public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr Position2() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr Position2(ValueType x_, ValueType y_) noexcept
        : x{x_}
        , y{y_}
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
     *  @param [in] vec 移動量
     *  @return     加算結果の位置を返します。
     */
    [[nodiscard]]
    constexpr Self operator+(const Vector& vec) const noexcept
    {
        return {.x = x + vec.x, .y = y + vec.y};
    }

    /*!
     *  @brief      - 演算子です。
     *  @param [in] vec 移動量
     *  @return     減算結果の位置を返します。
     */
    [[nodiscard]]
    constexpr Self operator-(const Vector& vec) const noexcept
    {
        return {.x = x - vec.x, .y = y - vec.y};
    }

    /*!
     *  @brief      += 演算子です。
     *  @param [in] vec 移動量
     *  @return     加算結果の自身の参照を返します。
     */
    constexpr Self& operator+=(const Vector& vec) noexcept
    {
        x += vec.x;
        y += vec.y;
        return *this;
    }

    /*!
     *  @brief      -= 演算子です。
     *  @param [in] vec 移動量
     *  @return     減算結果の自身の参照を返します。
     */
    constexpr Self& operator-=(const Vector& vec) noexcept
    {
        x -= vec.x;
        y -= vec.y;
        return *this;
    }

public:
    /*!
     *  @brief      - 演算子です。
     *  @param [in] other 比較対象
     *  @return     比較対象から自身への移動量を返します。
     */
    [[nodiscard]]
    constexpr Vector operator-(const Self& other) const noexcept
    {
        return {.x = x - other.x, .y = y - other.y};
    }

public:
    ValueType x = static_cast<ValueType>(0);  //!< X 座標
    ValueType y = static_cast<ValueType>(0);  //!< Y 座標
};
//------------------------------------------------------------------------------
/*!
 *  @brief エイリアス
 */
//------------------------------------------------------------------------------
using Position2f  = Position2<float>;
using Position2d  = Position2<double>;
using Position2ld = Position2<long double>;
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------