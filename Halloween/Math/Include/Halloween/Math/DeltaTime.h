//------------------------------------------------------------------------------
/*! @file
 *  @brief     デルタタイムを表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/FrameTime.h"
#include "Halloween/Math/MacroDefine.h"
#include "Halloween/Math/TimeUnitTag.h"
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @addtogroup MathTime 時間
 *  @{
 */
//------------------------------------------------------------------------------
/*!
 *  @brief デルタタイムを表します。
 * 
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
class DeltaTime final
{
private:
    /*!
     *  @brief 自身の型です。
     */
    using Self = DeltaTime;

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief フレーム時間の型です。
     */
    using FrameTimeType = FrameTime<ValueType>;

public:
    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in] sec 秒単位の経過時間です。
     * 
     *  @pre 引数 sec は 0 以上の値を指定してください。
     */
    HW_NODISCARD explicit constexpr DeltaTime(ValueType sec) noexcept;

    /*!
     *  @brief コンストラクタです。
     *  
     *  ミリ秒単位で初期化します。
     * 
     *  @tparam U 算術型です。
     * 
     *  @param[in]            タグです。
     *  @param[in] prev_ts    直前までの経過時間です。
     *  @param[in] current_ts 現在までの経過時間です。
     * 
     *  @pre 引数 current_ts は 引数 prev_ts 以上の値を指定してください。
     */
    template<Arithmetic U>
    HW_NODISCARD explicit constexpr DeltaTime(MilliSecondUnitTag, U prev_ts, U current_ts) noexcept;

    /*!
     *  @brief コンストラクタです。
     * 
     *  マイクロ秒単位で初期化します。
     * 
     *  @tparam U 算術型です。
     * 
     *  @param[in]            タグです。
     *  @param[in] prev_ts    直前までの経過時間です。
     *  @param[in] current_ts 現在までの経過時間です。
     * 
     *  @pre 引数 current_ts は 引数 prev_ts 以上の値を指定してください。
     */
    template<Arithmetic U>
    HW_NODISCARD explicit constexpr DeltaTime(MicroSecondUnitTag, U prev_ts, U current_ts) noexcept;

    /*!
     *  @brief コンストラクタです。
     * 
     *  ナノ秒単位で初期化します。
     * 
     *  @tparam U 算術型です。
     * 
     *  @param[in]            タグです。
     *  @param[in] prev_ts    直前までの経過時間です。
     *  @param[in] current_ts 現在までの経過時間です。
     * 
     *  @pre 引数 current_ts は 引数 prev_ts 以上の値を指定してください。
     */
    template<Arithmetic U>
    HW_NODISCARD explicit constexpr DeltaTime(NanoSecondUnitTag, U prev_ts, U current_ts) noexcept;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in] prev_ts    直前までの経過時間です。
     *  @param[in] current_ts 現在までの経過時間です。
     * 
     *  @pre 引数 current_ts は 引数 prev_ts 以上の値を指定してください。
     */
    HW_NODISCARD explicit constexpr DeltaTime(FrameTimeType prev_ts, FrameTimeType current_ts) noexcept;

public:
    /*!
     *  @brief  デルタタイムを取得します。
     * 
     *  @return 秒単位のデルタタイムを返します。
     */
    HW_NODISCARD constexpr ValueType seconds() const noexcept;

    /*!
     *  @brief  デルタタイムを取得します。
     * 
     *  @return ミリ秒単位のデルタタイムを返します。
     */
    HW_NODISCARD constexpr ValueType milliSeconds() const noexcept;

    /*!
     *  @brief  デルタタイムを取得します。
     * 
     *  @return マイクロ秒単位のデルタタイムを返します。
     */
    HW_NODISCARD constexpr ValueType microSeconds() const noexcept;

    /*!
     *  @brief  デルタタイムを取得します。
     * 
     *  @return ナノ秒単位のデルタタイムを返します。
     */
    HW_NODISCARD constexpr ValueType nanoSeconds() const noexcept;

private:
    ValueType mValue = cZero<ValueType>; //!< 直前のフレームから現在のフレームまでの経過時間です。
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス定義
 */
//------------------------------------------------------------------------------
using DeltaTimef  = DeltaTime<float>;
using DeltaTimed  = DeltaTime<double>;
using DeltaTimeld = DeltaTime<long double>;
//------------------------------------------------------------------------------
/*! 
 *  @} 
 */
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/DeltaTime.hpp"