//------------------------------------------------------------------------------
//! @file
//! @brief     2 次元空間上の位置を表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/MacroDefine.h"

// std
#include <compare>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief 2 次元空間上の位置を表します。
 * 
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
class Position2 final
{
public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

public:
    /*!
     *  @brief コンストラクタです。
     */
    HW_NODISCARD explicit constexpr Position2() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     */
    HW_NODISCARD explicit constexpr Position2(ValueType x_, ValueType y_) noexcept
        : x{x_}
        , y{y_}
    {}

public:
    /*!
     *  @brief 三方比較演算子です。
     * 
     *  @param[in] other 比較対象です。
     * 
     *  @return 比較結果を返します。
     */
    HW_NODISCARD auto operator<=>(const Position2& other) const noexcept = default;

public:
    ValueType x = cZero<ValueType>;  //!< X 座標の値です。
    ValueType y = cZero<ValueType>;  //!< Y 座標の値です。
};
//------------------------------------------------------------------------------
using Position2f  = Position2<float>;
using Position2d  = Position2<double>;
using Position2ld = Position2<long double>;
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------