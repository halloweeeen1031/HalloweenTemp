//------------------------------------------------------------------------------
//! @file
//! @brief     距離を表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/DistanceUnitTag.h"
#include "Halloween/Math/MacroDefine.h"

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
 *  @brief 距離を表します。
 *
 *  メートル基準です。
 * 
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
class Distance final
{
private:
    /*!
     *  @brief 自身の型です。
     */
    using Self = Distance;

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
    HW_NODISCARD explicit constexpr Distance() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in]    タグです。
     *  @param[in] km キロメートル単位の距離です。
     */
    HW_NODISCARD explicit constexpr Distance(KilometerUnitTag, ValueType km) noexcept;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in]   タグです。
     *  @param[in] m メートル単位の距離です。
     */
    HW_NODISCARD explicit constexpr Distance(MeterUnitTag, ValueType m) noexcept;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in]    タグです。
     *  @param[in] cm センチメートル単位の距離です。
     */
    HW_NODISCARD explicit constexpr Distance(CentimeterUnitTag, ValueType cm) noexcept;

public:
    /*!
     *  @brief 距離を取得します。
     * 
     *  @return キロメートル単位の距離を返します。
     */
    HW_NODISCARD constexpr ValueType km() const noexcept;

    /*!
     *  @brief 距離を取得します。
     * 
     *  @return メートル単位の距離を返します。
     */
    HW_NODISCARD constexpr ValueType m() const noexcept;

    /*!
     *  @brief 距離を取得します。
     *
     *  @return センチメートル単位の距離を返します。
     */
    HW_NODISCARD constexpr ValueType cm() const noexcept;

public:
    /*!
     *  @brief '+' 単項演算子です。
     *
     *  @return 元の距離のプラスを返します。
     */
    HW_NODISCARD constexpr Distance operator+() const noexcept;

    /*!
     *  @brief '-' 単項演算子です。
     *
     *  @return 元の距離のマイナスを返します。
     */
    HW_NODISCARD constexpr Distance operator-() const noexcept;

public:
    /*!
     *  @brief 三方比較演算子です。
     *
     *  @param[in] other 比較対象です。
     *
     *  @return 比較結果を返します。
     */
    HW_NODISCARD auto operator<=>(const Distance& other) const noexcept = default;

public:
    /*!
     *  @brief '+' 演算子です。
     *
     *  @param[in] dist 加算する距離です。
     *
     *  @return 加算結果の距離を返します。
     */
    HW_NODISCARD constexpr Distance operator+(Distance dist) const noexcept;

    /*!
     *  @brief '-' 演算子です。
     *
     *  @param[in] dist 減算する距離です。
     *
     *  @return 減算結果の距離を返します。
     */
    HW_NODISCARD constexpr Distance operator-(Distance dist) const noexcept;

    /*!
     *  @brief '+=' 演算子です。
     *
     *  @param[in] dist 加算する距離です。
     *
     *  @return 加算結果の自身の参照を返します。
     */
    constexpr Distance& operator+=(Distance dist) noexcept;

    /*!
     *  @brief '-=' 演算子です。
     *
     *  @param[in] dist 減算する距離です。
     *
     *  @return 減算結果の自身の参照を返します。
     */
    constexpr Distance& operator-=(Distance dist) noexcept;

public:
    /*!
     *  @brief '*' 演算子です。
     *
     *  @param[in] scalar 乗算するスカラー値です。
     *
     *  @return 乗算結果の距離を返します。
     */
    HW_NODISCARD constexpr Distance operator*(ScalarType scalar) const noexcept;

    /*!
     *  @brief '/' 演算子です。
     *
     *  @param[in] scalar 除算するスカラー値です。
     *
     *  @pre 引数 scalar は 0 以外の値を指定してください。
     *
     *  @return 除算結果の距離を返します。
     */
    HW_NODISCARD constexpr Distance operator/(ScalarType scalar) const noexcept;

    /*!
     *  @brief '*=' 演算子です。
     *
     *  @param[in] scalar 乗算するスカラー値です。
     *
     *  @return 乗算結果の自身の参照を返します。
     */
    constexpr Distance& operator*=(ScalarType scalar) noexcept;

    /*!
     *  @brief '/=' 演算子です。
     *
     *  @param[in] scalar 除算するスカラー値です。
     *
     *  @pre 引数 scalar は 0 以外の値を指定してください。
     *
     *  @return 除算結果の自身の参照を返します。
     */
    constexpr Distance& operator/=(ScalarType scalar) noexcept;

private:
    ValueType mMeter = cZero<ValueType>;  //!< メートル単位の値です。
};
//------------------------------------------------------------------------------
using Distancef  = Distance<float>;
using Distanced  = Distance<double>;
using Distanceld = Distance<long double>;
//------------------------------------------------------------------------------
/*! 
 *  @} 
 */
 //------------------------------------------------------------------------------
 /*!
  *  @addtogroup MathLiterals ユーザー定義リテラル
  *  @{
  */
//------------------------------------------------------------------------------
inline namespace literals {
//------------------------------------------------------------------------------
/*!
 *  @brief 距離を表すリテラル定義です。
 *
 *  @param[in] val 変換する値です。
 *
 *  @return キロメートル単位の距離を返します。
 */
inline constexpr Distancef operator""_km(long double val) noexcept
{
    return Distancef(cKilometerUnitTag, static_cast<Distancef::ValueType>(val));
}
//------------------------------------------------------------------------------
/*!
 *  @brief 距離を表すリテラル定義です。
 *
 *  @param[in] val 変換する値です。
 *
 *  @return メートル単位の距離を返します。
 */
inline constexpr Distancef operator""_m(long double val) noexcept
{
    return Distancef(cMeterUnitTag, static_cast<Distancef::ValueType>(val));
}
//------------------------------------------------------------------------------
/*!
 *  @brief 距離を表すリテラル定義です。
 *
 *  @param[in] val 変換する値です。
 *
 *  @return センチメートル単位の距離を返します。
 */
inline constexpr Distancef operator""_cm(long double val) noexcept
{
    return Distancef(cCentimeterUnitTag, static_cast<Distancef::ValueType>(val));
}
//------------------------------------------------------------------------------
} // namespace halloween::math::literals
//------------------------------------------------------------------------------
/*!
 *  @}
 */
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/Distance.hpp"