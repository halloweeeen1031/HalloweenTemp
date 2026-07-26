//------------------------------------------------------------------------------
/*! @file
 *  @brief     2 次元空間上の位置
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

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
    explicit constexpr Position2(T x_, T y_) noexcept
        : x{x_}
        , y{y_}
    {
    }

public:
    /*!
     *  @brief            三方比較演算子です。
     *  @param [in] other 比較対象です。
     *  @return           比較結果を返します。
     */
    auto <=> (const Self& other) const noexcept = default;

public:
    T x = static_cast<T>(0);  //!< X 座標
    T y = static_cast<T>(0);  //!< Y 座標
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