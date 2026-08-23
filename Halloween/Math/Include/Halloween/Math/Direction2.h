//------------------------------------------------------------------------------
//! @file
//! @brief     2 次元空間上の方向を表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/MacroDefine.h"
#include "Halloween/Math/Position2.h"
#include "Halloween/Math/Vector2.h"

// std
#include <compare>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @addtogroup MathMotion 運動
 *  @{
 */
//------------------------------------------------------------------------------
/*!
 *  @brief 2 次元空間上の方向を表します。
 *
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
class Direction2 final
{
private:
    /*!
     *  @brief 自身の型です。
     */
    using Self = Direction2;

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief ベクトルの型です。
     */
    using VectorType = Vector2<ValueType>;

    /*!
     *  @brief 座標の型です。
     */
    using PositionType = Position2<ValueType>;

public:
    /*!
     *  @brief 上方向を表す値を取得します。
     * 
     *  @return 上方向を表す値を返します。
     */
    HW_NODISCARD static inline constexpr Direction2 Up() noexcept;

    /*!
     *  @brief 下方向を表す値を取得します。
     *
     *  @return 下方向を表す値を返します。
     */
    HW_NODISCARD static inline constexpr Direction2 Down() noexcept;

    /*!
     *  @brief 右方向を表す値を取得します。
     * 
     *  @return 右方向を表す値を返します。
     */
    HW_NODISCARD static inline constexpr Direction2 Right() noexcept;

    /*!
     *  @brief 左方向を表す値を取得します。
     *
     *  @return 左方向を表す値を返します。
     */
    HW_NODISCARD static inline constexpr Direction2 Left() noexcept;

public:
    /*!
     *  @brief コンストラクタです。
     * 
     *  ゼロで初期化します。
     */
    HW_NODISCARD explicit constexpr Direction2() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in] x X 成分です。
     *  @param[in] y Y 成分です。
     */
    HW_NODISCARD explicit constexpr Direction2(ValueType x, ValueType y) noexcept;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in] value 方向を表す値です。
     */
    HW_NODISCARD explicit constexpr Direction2(const VectorType& value_) noexcept;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in] from 出発位置です。
     *  @param[in] to   目標位置です。
     */
    HW_NODISCARD explicit constexpr Direction2(const PositionType& from, const PositionType& to) noexcept;

public:
    /*!
     *  @brief 方向を取得します。
     * 
     *  @return 2 次元空間上の方向を返します。
     */
    HW_NODISCARD constexpr const VectorType& value() const noexcept;

public:
    /*!
     *  @brief '+' 単項演算子です。
     *
     *  @return 元の方向のプラスを返します。
     */
    HW_NODISCARD constexpr Direction2 operator+() const noexcept;

    /*!
     *  @brief '-' 単項演算子です。
     *
     *  @return 元の方向のマイナスを返します。
     */
    HW_NODISCARD constexpr Direction2 operator-() const noexcept;

public:
    /*!
     *  @brief '==' 演算子です。
     *
     *  @param[in] other 比較対象です。
     *
     *  @retval true  比較対象と等しいです。
     *  @retval false 比較対象と等しくないです。
     */
    HW_NODISCARD constexpr bool operator==(const Direction2& other) const noexcept = default;

private:
    VectorType mValue{};  //!< 方向を表す値です。
};
//------------------------------------------------------------------------------
using Direction2f  = Direction2<float>;
using Direction2d  = Direction2<double>;
using Direction2ld = Direction2<long double>;
//------------------------------------------------------------------------------
/*! 
 *  @} 
 */
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/Direction2.hpp"