
//------------------------------------------------------------------------------
//! @file
//! @brief     スピードを表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/MacroDefine.h"
#include "Halloween/Math/SpeedUnitTag.h"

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
 *  @brief スピードを表します。
 * 
 *  m/s 基準です。
 *
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
class Speed final
{
private:
    /*!
     *  @brief 自身の型です。
     */
    using Self = Speed;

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
    HW_NODISCARD explicit constexpr Speed() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in]       タグです。
     *  @param[in] kmph_ km/h 単位のスピードです。
     */
    HW_NODISCARD explicit constexpr Speed(KilometerPerHourUnitTag, ValueType kmph_) noexcept;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in]      タグです。
     *  @param[in] mps_ m/s 単位のスピードです。
     */
    HW_NODISCARD explicit constexpr Speed(MeterPerSecondUnitTag, ValueType mps_) noexcept;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in]       タグです。
     *  @param[in] cmps_ cm/s 単位のスピードです。
     */
    HW_NODISCARD explicit constexpr Speed(CentimeterPerSecondUnitTag, ValueType cmps_) noexcept;

public:
    /*!
    *  @brief スピードを返します。
    *
    *  @return km/h 単位のスピードを返します。
    */
    HW_NODISCARD constexpr ValueType kmph() const noexcept;

    /*!
    *  @brief スピードを返します。
    *
    *  @return m/s 単位のスピードを返します。
    */
    HW_NODISCARD constexpr ValueType mps() const noexcept;

    /*!
    *  @brief スピードを返します。
    *
    *  @return cm/s 単位のスピードを返します。
    */
    HW_NODISCARD constexpr ValueType cmps() const noexcept;

    /*!
    *  @brief スピードを返します。
    *
    *  @return m/frame 単位のスピードを返します。
    * 
    *  @todo 可変フレームに対応
    */
    HW_NODISCARD constexpr ValueType mpf() const noexcept;

public:
    /*!
     *  @brief 三方比較演算子です。
     *
     *  @param[in] other 比較対象です。
     *
     *  @return 比較結果を返します。
     */
    HW_NODISCARD auto operator<=>(const Speed& other) const noexcept = default;

public:
    /*!
     *  @brief '*' 演算子です。
     *
     *  @param[in] scalar 乗算するスカラーです。
     *
     *  @return 乗算結果のスピードを返します。
     */
    HW_NODISCARD constexpr Speed operator*(ScalarType scalar) const noexcept;

    /*!
     *  @brief '/' 演算子です。
     *
     *  @param[in] scalar 除算するスカラーです。
     *
     *  @pre 引数 scalar は 0 以外の値を指定してください。
     *
     *  @return 除算結果のスピードを返します。
     */
    HW_NODISCARD constexpr Speed operator/(ScalarType scalar) const noexcept;

    /*!
     *  @brief '*=' 演算子です。
     *
     *  @param[in] scalar 乗算するスカラーです。
     *
     *  @return 乗算結果のスピードの参照を返します。
     */
    constexpr Speed& operator*=(ScalarType scalar) noexcept;

    /*!
     *  @brief '/=' 演算子です。
     *
     *  @param[in] scalar 除算するスカラーです。
     *
     *  @pre 引数 scalar は 0 以外の値を指定してください。
     *
     *  @return 除算結果のスピードの参照を返します。
     */
    constexpr Speed& operator/=(ScalarType scalar) noexcept;

private:
    ValueType mMeterPerSecond = cZero<ValueType>; //!< m/s 単位のスピードです。
};
//------------------------------------------------------------------------------
using Speedf  = Speed<float>;
using Speedd  = Speed<double>;
using Speedld = Speed<long double>;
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
 *  @brief スピードを表すリテラル定義です。
 *
 *  @param[in] val 変換する値です。
 *
 *  @return km/h 単位のスピードを返します。
 */
inline constexpr Speedf operator""_kmph(long double val) noexcept
{
    return Speedf(cKilometerPerHourUnit, static_cast<Speedf::ValueType>(val));
}
//------------------------------------------------------------------------------
/*!
 *  @brief スピードを表すリテラル定義です。
 *
 *  @param[in] val 変換する値です。
 *
 *  @return m/s 単位のスピードを返します。
 */
inline constexpr Speedf operator""_mps(long double val) noexcept
{
    return Speedf(cMeterPerSecondUnit, static_cast<Speedf::ValueType>(val));
}
//------------------------------------------------------------------------------
/*!
 *  @brief スピードを表すリテラル定義です。
 *
 *  @param[in] val 変換する値です。
 *
 *  @return cm/s 単位のスピードを返します。
 */
inline constexpr Speedf operator""_cmps(long double val) noexcept
{
    return Speedf(cCentimeterPerSecondUnit, static_cast<Speedf::ValueType>(val));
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
#include "Halloween/Math/Speed.hpp"