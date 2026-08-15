//------------------------------------------------------------------------------
/*! @file
 *  @brief     フレームカウンタを表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/Frame.h"
#include "Halloween/Math/MacroDefine.h"
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @addtogroup MathTime 時間
 *  @{
 */
//------------------------------------------------------------------------------
/*!
*  @brief 経過フレーム数をカウントします。
* 
*  @tparam T 浮動小数点数型です。
*/
template<std::floating_point T>
class FrameCounter final
{
private:
    /*!
     *  @brief 自身の型です。
     */
    using Self = FrameCounter;

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

public:
    /*!
     *  @brief コンストラクタです。
     * 
     *  ゼロで初期化します。
     */
    HW_NODISCARD explicit constexpr FrameCounter() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @tparam U 整数型です。
     * 
     *  @param[in] f 初期フレーム数です。
     */
    template<std::integral U>
    HW_NODISCARD explicit constexpr FrameCounter(Frame<U> f) noexcept;

public:
    /*!
     *  @brief リセットします。
     * 
     *  ゼロフレームにリセットします。
     */
    constexpr void reset() noexcept;

    /*!
     *  @brief フレーム数を設定します。
     * 
     *  @tparam U 整数型です。
     * 
     *  @param[in] f 設定するフレーム数です。
     */
    template<std::integral U>
    constexpr void set(Frame<U> f) noexcept;

    /*!
     *  @brief フレーム数を加算します。
     * 
     *  @tparam U 整数型です。
     * 
     *  @param[in] f 加算するフレーム数です。
     */
    template<std::integral U>
    constexpr void add(Frame<U> f) noexcept;

    /*!
     *  @brief フレーム数を減算します。
     * 
     *  @tparam U 整数型です。
     * 
     *  @param [in] f 減算するフレーム数です。
     */
    template<std::integral U>
    constexpr void sub(Frame<U> f) noexcept;

public:
    /*!
     *  @brief 経過フレーム数がゼロか取得します。
     * 
     *  @retval true  経過フレーム数が 0 です。
     *  @retval false 経過フレーム数が 0 以外の値です。
     */
    HW_NODISCARD constexpr bool isZero() const noexcept;

    /*!
     *  @brief 指定フレーム数を過ぎているか取得します。
     * 
     *  @tparam U 整数型です。
     * 
     *  @retval true  経過フレーム数が引数 f より大きいです。
     *  @retval false 経過フレーム数が引数 f 以下です。
     */
    template<std::integral U>
    HW_NODISCARD constexpr bool isGreaterThan(Frame<U> f) const noexcept;

    /*!
     *  @brief  指定フレーム数を経過していないか取得します。
     * 
     *  @tparam U 整数型です。
     * 
     *  @retval true  経過フレーム数が引数 f より小さいです。
     *  @retval false 経過フレーム数が引数 f 以上です。
     */
    template<std::integral U>
    HW_NODISCARD constexpr bool isLessThan(Frame<U> f) const noexcept;

    /*!
     *  @brief  指定フレーム数を経過しているか取得します。
     * 
     *  @tparam U 整数型です。
     * 
     *  @retval true  経過フレーム数が引数 f 以上です。
     *  @retval false 経過フレーム数が引数 f より小さいです。
     */
    template<std::integral U>
    HW_NODISCARD constexpr bool isGreaterThanOrEqualTo(Frame<U> f) const noexcept;

    /*!
     *  @brief  指定フレーム数が経過していない、または丁度経過したか取得します。
     * 
     *  @tparam U 整数型です。
     * 
     *  @retval true  経過フレーム数が引数 f 以下です。 
     *  @retval false 経過フレーム数が引数 f より大きいです。
     */
    template<std::integral U>
    HW_NODISCARD constexpr bool isLessThanOrEqualTo(Frame<U> f) const noexcept;

private:
    ValueType mCount = cZero<ValueType>; //!< 経過フレーム数です。
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス定義
 */
//------------------------------------------------------------------------------
using FrameCounterf  = FrameCounter<float>;
using FrameCounterd  = FrameCounter<double>;
using FrameCounterld = FrameCounter<long double>;
//------------------------------------------------------------------------------
/*! 
 *  @} 
 */
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/FrameCounter.hpp"