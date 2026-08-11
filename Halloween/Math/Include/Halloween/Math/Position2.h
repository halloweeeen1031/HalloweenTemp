//------------------------------------------------------------------------------
/*! @file
 *  @brief     2 次元空間上の位置を表すクラスです。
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
 *  @brief    2 次元空間上の位置を表します。
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
struct Position2 final
{
private:
    // TODO() 共通定義に移行する
    static constexpr T cZero = static_cast<T>(0);  //!< ゼロ値です。

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

public:
    /*!
     *  @brief コンストラクタです。
     */
    [[nodiscard]]
    explicit constexpr Position2() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     */
    [[nodiscard]]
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
    [[nodiscard]]
    auto operator<=>(const Position2& other) const noexcept = default;

public:
    ValueType x = cZero;  //!< X 座標
    ValueType y = cZero;  //!< Y 座標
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