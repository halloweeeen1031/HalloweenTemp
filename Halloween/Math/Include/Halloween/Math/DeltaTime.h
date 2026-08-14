//------------------------------------------------------------------------------
/*! @file
 *  @brief      デルタタイムを表すクラスです。
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/FrameTime.h"
#include "Halloween/Math/MacroDefine.h"
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief ミリ秒の単位を表すタグです。
 */
struct MilliSecondUnitTag final
{
    //!< コンストラクタです。
    explicit constexpr MilliSecondUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
*  @brief マイクロ秒の単位を表すタグです。
*/
struct MicroSecondUnitTag final
{
    //!< コンストラクタです。
    explicit constexpr MicroSecondUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
*  @brief ナノ秒の単位を表すタグです。
*/
struct NanoSecondUnitTag final
{
    //!< コンストラクタです。
    explicit constexpr NanoSecondUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief    デルタタイムを表します。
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
     *  @brief          コンストラクタです。
     *  @param [in] sec 経過時間 [sec] です。
     */
    HW_NODISCARD explicit constexpr DeltaTime(ValueType sec) noexcept;

    /*!
     *  @brief                 コンストラクタです。
     *  @details               ミリ秒を元に初期化します。
     *  @tparam U              算術型です。
     *  @param [in]            タグです。
     *  @param [in] prev_ts    直前までのフレーム時間です。
     *  @param [in] current_ts 現在までのフレーム時間です。
     */
    template<Arithmetic U>
    HW_NODISCARD explicit constexpr DeltaTime(MilliSecondUnitTag, U prev_ts, U current_ts) noexcept;

    /*!
     *  @brief                 コンストラクタです。
     *  @details               マイクロ秒を元に初期化します。
     *  @tparam U              算術型です。
     *  @param [in]            タグです。
     *  @param [in] prev_ts    直前までのフレーム時間です。
     *  @param [in] current_ts 現在までのフレーム時間です。
     */
    template<Arithmetic U>
    HW_NODISCARD explicit constexpr DeltaTime(MicroSecondUnitTag, U prev_ts, U current_ts) noexcept;

    /*!
     *  @brief                 コンストラクタです。
     *  @details               ナノ秒を元に初期化します。
     *  @tparam U              算術型です。
     *  @param [in]            タグです。
     *  @param [in] prev_ts    直前までのフレーム時間です。
     *  @param [in] current_ts 現在までのフレーム時間です。
     */
    template<Arithmetic U>
    HW_NODISCARD explicit constexpr DeltaTime(NanoSecondUnitTag, U prev_ts, U current_ts) noexcept;

    /*!
     *  @brief                 コンストラクタです。
     *  @param [in] prev_ts    直前までのフレーム時間です。
     *  @param [in] current_ts 現在までのフレーム時間です。
     */
    HW_NODISCARD explicit constexpr DeltaTime(FrameTimeType prev_ts, FrameTimeType current_ts) noexcept;

public:
    /*!
     *  @brief  デルタタイムを取得します。
     *  @return 秒単位のデルタタイムを返します。
     */
    HW_NODISCARD constexpr ValueType seconds() const noexcept;

    /*!
     *  @brief  デルタタイムを取得します。
     *  @return ミリ秒単位のデルタタイムを返します。
     */
    HW_NODISCARD constexpr ValueType milliSeconds() const noexcept;

    /*!
     *  @brief  デルタタイムを取得します。
     *  @return マイクロ秒単位のデルタタイムを返します。
     */
    HW_NODISCARD constexpr ValueType microSeconds() const noexcept;

    /*!
     *  @brief  デルタタイムを取得します。
     *  @return ナノ秒単位のデルタタイムを返します。
     */
    HW_NODISCARD constexpr ValueType nanoSeconds() const noexcept;

private:
    /*!
     *  @brief 秒 -> ミリ秒に変換するための定数です。
     */
    static constexpr ValueType cSecToMilliSec = static_cast<ValueType>(1'000);

    /*!
     *  @brief 秒 -> マイクロ秒に変換するための定数です。
     */
    static constexpr ValueType cSecToMicroSec = static_cast<ValueType>(1'000'000);

    /*!
     *  @brief 秒 -> ナノ秒に変換するための定数です。
     */
    static constexpr ValueType cSecToNanoSec = static_cast<ValueType>(1'000'000'000);

    /*!
     *  @brief ミリ秒 -> 秒に変換するための定数です。
     */
    static constexpr ValueType cMilliSecToSec = cOne<ValueType> / static_cast<ValueType>(1'000);

    /*!
     *  @brief マイクロ秒 -> 秒に変換するための定数です。
     */
    static constexpr ValueType cMicroSecToSec = cOne<ValueType> / static_cast<ValueType>(1'000'000);

    /*!
     *  @brief ナノ秒 -> 秒に変換するための定数です。
     */
    static constexpr ValueType cNanoSecToSec = cOne<ValueType> / static_cast<ValueType>(1'000'000'000);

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
 *  定数定義
 */
//------------------------------------------------------------------------------
inline constexpr MilliSecondUnitTag cMilliSecondUnitTag{};
inline constexpr MicroSecondUnitTag cMicroSecondUnitTag{};
inline constexpr NanoSecondUnitTag  cNanoSecondUnitTag{};
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/DeltaTime.hpp"