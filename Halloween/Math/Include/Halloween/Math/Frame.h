//------------------------------------------------------------------------------
/*! @file
 *  @brief     フレームを表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/MacroDefine.h"

// std
#include <compare>
#include <cstdint>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @addtogroup MathTime 時間
 *  @{
 */
//------------------------------------------------------------------------------
/*!
 *  @brief フレーム数を表します。
 * 
 *  @tparam T 整数型です。
 */
template<std::integral T>
class Frame final
{
private:
    /*!
     *  @brief 自身の型です。
     */
    using Self = Frame;

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief スカラーの型です。
     */
    using Scaler = ValueType;

public:
    /*!
     *  @brief コンストラクタです。
     *  
     *  ゼロフレームで初期化します。
     */
    HW_NODISCARD explicit constexpr Frame() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in] frame フレーム数です。
     */
    HW_NODISCARD explicit constexpr Frame(ValueType frame) noexcept;

public:
    /*!
     *  @brief フレーム数を取得します。
     * 
     *  @return フレーム数を返します。
     */
    HW_NODISCARD constexpr ValueType value() const noexcept;

    /*!
     *  @brief ゼロか取得します。
     * 
     *  @retval true  フレーム数が 0 です。
     *  @retval false フレーム数が 0 以外の値です。
     */
    HW_NODISCARD constexpr bool isZero() const noexcept;

public:
    /*!
     *  @brief '+' 単項演算子です。
     * 
     *  @return 元のフレーム数のプラスを返します。
     */
    HW_NODISCARD constexpr Frame operator+() const noexcept;

    /*!
     *  @brief '-' 単項演算子です。
     * 
     *  @return 元のフレーム数のマイナスを返します。
     */
    HW_NODISCARD constexpr Frame operator-() const noexcept;

public:
    /*!
     *  @brief 三方比較演算子です。
     * 
     *  @param[in] other 比較対象です。
     * 
     *  @return 比較結果を返します。
     */
    HW_NODISCARD auto operator<=>(const Frame& other) const noexcept = default;

public:
    /*!
     *  @brief '+' 演算子です。
     * 
     *  @param[in] f 加算するフレーム数です。
     * 
     *  @return 加算結果のフレーム数を返します。
     */
    HW_NODISCARD constexpr Frame operator+(Frame f) const noexcept;

    /*!
     *  @brief '-' 演算子です。
     * 
     *  @param[in] f 減算するフレーム数です。
     * 
     *  @return 減算結果のフレーム数を返します。
     */
    HW_NODISCARD constexpr Frame operator-(Frame f) const noexcept;

    /*!
     *  @brief '+=' 演算子です。
     * 
     *  @param[in] f 加算するフレーム数です。
     * 
     *  @return 加算結果の自身の参照を返します。
     */
    constexpr Frame& operator+=(Frame f) noexcept;

    /*!
     *  @brief '-=' 演算子です。
     * 
     *  @param[in] f 減算するフレーム数です。
     * 
     *  @return 減算結果の自身の参照を返します。
     */
    constexpr Frame& operator-=(Frame f) noexcept;

public:
    /*!
     *  @brief '*' 演算子です。
     * 
     *  @param[in] scaler 乗算するスカラ値です。
     * 
     *  @return 乗算結果のフレーム数を返します。
     */
    HW_NODISCARD constexpr Frame operator*(Scaler scaler) const noexcept;

    /*!
     *  @brief '/' 演算子です。
     * 
     *  @param[in] scaler 除算するスカラ値です。
     * 
     *  @pre 引数 scaler は 0 以外の値を指定してください。
     * 
     *  @return 除算結果のフレーム数を返します。
     */
    HW_NODISCARD constexpr Frame operator/(Scaler scaler) const noexcept;

    /*!
     *  @brief '*=' 演算子です。
     * 
     *  @param[in] scaler 乗算するスカラ値です。
     * 
     *  @return 乗算結果の自身の参照を返します。
     */
    constexpr Frame& operator*=(Scaler scaler) noexcept;

    /*!
     *  @brief '/=' 演算子です。
     * 
     *  @param[in] scaler 除算するスカラ値です。
     * 
     *  @pre 引数 scaler は 0 以外の値を指定してください。
     * 
     *  @return 除算結果の自身の参照を返します。
     */
    constexpr Frame& operator/=(Scaler scaler) noexcept;

private:
    ValueType mValue = cZero<ValueType>; //!< フレーム数です。
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス定義
 */
//------------------------------------------------------------------------------
using Framei   = Frame<std::int32_t>;
using Framell  = Frame<std::int64_t>;
using Frameu   = Frame<std::uint32_t>;
using Frameull = Frame<std::uint64_t>;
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
 *  @brief フレーム数を表すリテラル定義です。
 * 
 *  @param[in] val 変換する値です。
 * 
 *  @return std::int32_t 型のフレーム数を返します。
 */
constexpr Framei operator""_Fi(unsigned long long val) noexcept
{
    return Framei(static_cast<Framei::ValueType>(val));
}
//------------------------------------------------------------------------------
/*!
 *  @brief フレーム数を表すリテラル定義です。
 * 
 *  @param[in] val 変換する値です。
 * 
 *  @return std::int64_t 型のフレーム数を返します。
 */
constexpr Framell operator""_Fll(unsigned long long val) noexcept
{
    return Framell(static_cast<Framell::ValueType>(val));
}
//------------------------------------------------------------------------------
/*!
 *  @brief フレーム数を表すリテラル定義です。
 * 
 *  @param[in] val 変換する値です。
 * 
 *  @return std::uint32_t 型のフレーム数を返します。
 */
constexpr Frameu operator""_Fu(unsigned long long val) noexcept
{
    return Frameu(static_cast<Frameu::ValueType>(val));
}
//------------------------------------------------------------------------------
/*!
 *  @brief フレーム数を表すリテラル定義です。
 * 
 *  @param[in] val 変換する値です。
 * 
 *  @return std::uint64_t 型のフレーム数を返します。
 */
constexpr Frameull operator""_Full(unsigned long long val) noexcept
{
    return Frameull(static_cast<Frameull::ValueType>(val));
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
#include "Halloween/Math/Frame.hpp"