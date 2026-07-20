//------------------------------------------------------------------------------
/*! @file
 *  @brief      算術共通処理
 *  @author     Halloween
 *  @copyright  (C) Halloween
 *  
 *  https://dexall.co.jp/articles/?p=2028#i-9
 */
//------------------------------------------------------------------------------
#pragma once

// NOTE() Windows API の min/max マクロは使用しない
#define NOMINMAX

// arch
#include "Core/Alias.h"
#include "Core/Concept.h"
#include "Core/Macro.h"

// std
#include <limits>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
template<Arithmetics T>
class Math final
{
    HW_STATIC_CLASS(Math);

public:
    /*!
     *  @brief イプシロン (許容誤差) を表す定数です。
     */
    static constexpr auto cEpsilon = std::numeric_limits<T>::epsilon();

    /*!
     *  @brief 0 を表す定数です。
     */
    static constexpr auto cZero = static_cast<T>(0);

    /*!
     *  @brief 1 を表す定数です。
     */
    static constexpr auto cOne = static_cast<T>(1);

    /*!
     *  @brief 最小値を表す定数です。
     */
    static constexpr auto cMin = std::numeric_limits<T>::lowest();

    /*!
     *  @brief 最大値を表す定数です。
     */
    static constexpr auto cMax = std::numeric_limits<T>::max();

public:
    /*!
     *  @brief     2 つの値が等しいか取得します。
     *  @param[in] a 比較対象の値
     *  @param[in] b 比較対象の値
     *  @param[in] e 許容誤差
     *  @return    2 つの値が等しい場合は true 、それ以外の場合は false を返します。
     *  @details   整数型の場合は、単純な等値比較を行います。
     */
    static constexpr bool isEqual(T a, T b, T e = cEpsilon) noexcept;

    /*!
     *  @brief     値が 0 か取得します。
     *  @param[in] value 値
     *  @param[in] e 許容誤差
     *  @return    値が 0 と等しい場合は true 、それ以外の場合は false を返します。
     *  @details   整数型の場合は、単純な等値比較を行います。
     */
    static constexpr bool isZero(T value, T e = cEpsilon) noexcept;

    /*!
     *  @brief     値が NaN か取得します。
     *  @param[in] value 値
     *  @return    値が NaN の場合は true 、それ以外の場合は false を返します。
     */
    static constexpr bool isNaN(T value) noexcept;

    /*!
     *  @brief     値が無限大か取得します。
     *  @param[in] value 値
     *  @return    値が無限大の場合は true 、それ以外の場合は false を返します。
     */
    static constexpr bool isInfinity(T value) noexcept;

public:
    /*!
     *  @brief     最大値を取得します。
     *  @param[in] a 比較対象の値
     *  @param[in] b 比較対象の値
     *  @return    a と b のうち、値が大きい方を返します。
     */
    static constexpr T max(T a, T b) noexcept;

    /*!
     *  @brief     最小値を取得します。
     *  @param[in] a 比較対象の値
     *  @param[in] b 比較対象の値
     *  @return    a と b のうち、値が小さい方を返します。
     */
    static constexpr T min(T a, T b) noexcept;

    /*!
     *  @brief     指定範囲にクランプした値を取得します。
     *  @param[in] value 値
     *  @param[in] min_val 最小値
     *  @param[in] max_val 最大値
     *  @return    value を min_val と max_val の範囲にクランプした値を返します。
     */
    static constexpr T clamp(T value, T min_val, T max_val) noexcept;

    /*!
     *  @brief     絶対値を取得します。
     *  @param[in] value 値
     *  @return    引数の絶対値を返します。
     */
    static constexpr T abs(T value) noexcept;

    /*!
     *  @brief     四捨五入した値を取得します。
     *  @param[in] value 値
     *  @return    四捨五入した値を返します。
     */
    static constexpr T round(T value) noexcept;
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
 //------------------------------------------------------------------------------
using MathS8  = Math<s8>;
using MathS16 = Math<s16>;
using MathS32 = Math<s32>;
using MathS64 = Math<s64>;
using MathU8  = Math<u8>;
using MathU16 = Math<u16>;
using MathU32 = Math<u32>;
using MathU64 = Math<u64>;
using MathF32 = Math<f32>;
using MathF64 = Math<f64>;
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Math.hpp"