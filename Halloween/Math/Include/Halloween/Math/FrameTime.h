//------------------------------------------------------------------------------
/*! @file
 *  @brief     フレーム時間を表すクラスです。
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
#include "Halloween/Math/TimeUnitTag.h"

// std
#include <compare>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @addtogroup MathTime 時間
 *  @{
 */
//------------------------------------------------------------------------------
/*!
 *  @brief フレーム時間を表します。
 * 
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
class FrameTime final
{
private:
    /*!
     *  @brief 自身の型です。
     */
    using Self = FrameTime;

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

public:
    static constexpr ValueType cBaseFPS = static_cast<ValueType>(60); //!< ベースの FPS です。

public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr FrameTime() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in]     タグです。
     *  @param[in] sec 秒単位のフレーム時間です。
     */
    HW_NODISCARD explicit constexpr FrameTime(SecondUnitTag, ValueType sec) noexcept;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @tparam U フレーム数の値型です。
     * 
     *  @param[in] fps FPS です。
     * 
     *  @pre 引数 fps は 0 より大きい値を指定してください。
     */
    template<std::integral U>
    HW_NODISCARD explicit constexpr FrameTime(U fps) noexcept;

public:
    /*!
     *  @brief 1 フレームあたりの時間です。
     * 
     *  @return 1 フレームあたりの秒数を返します。
     */
    HW_NODISCARD constexpr ValueType seconds() const noexcept;

public:
    /*!
     *  @brief '+' 単項演算子です。
     * 
     *  @return 元のフレーム時間のプラスを返します。
     */
    HW_NODISCARD constexpr FrameTime operator+() const noexcept;

    /*!
     *  @brief '-' 単項演算子です。
     * 
     *  @return 元のフレーム時間のマイナスを返します。
     */
    HW_NODISCARD constexpr FrameTime operator-() const noexcept;

public:
    /*!
     *  @brief 三方比較演算子です。
     * 
     *  @param[in] other 比較対象です。
     * 
     *  @return 比較結果を返します。
     */
    HW_NODISCARD auto operator<=>(const FrameTime& other) const noexcept = default;

public:
    /*!
     *  @brief '+' 演算子です。
     * 
     *  @param[in] f 加算するフレーム時間です。
     * 
     *  @return 加算結果のフレーム時間を返します。
     */
    HW_NODISCARD constexpr FrameTime operator+(FrameTime t) const noexcept;

    /*!
     *  @brief '-' 演算子です。
     * 
     *  @param[in] f 減算するフレーム時間です。
     * 
     *  @return 減算結果のフレーム時間を返します。
     */
    HW_NODISCARD constexpr FrameTime operator-(FrameTime t) const noexcept;

    /*!
     *  @brief '+=' 演算子です。
     * 
     *  @param[in] f 加算するフレーム時間です。
     * 
     *  @return 加算結果の自身の参照を返します。
     */
    constexpr FrameTime& operator+=(FrameTime t) noexcept;

    /*!
     *  @brief '-=' 演算子です。
     * 
     *  @param[in] f 減算するフレーム時間です。
     * 
     *  @return 減算結果の自身の参照を返します。
     */
    constexpr FrameTime& operator-=(FrameTime t) noexcept;

public:
    /*!
     *  @brief '*' 演算子です。
     * 
     *  @tparam U フレーム数の値型です。
     * 
     *  @param[in] f フレーム数です。
     * 
     *  @return 引数 f の秒数を返します。
     */
    template<std::integral U>
    HW_NODISCARD constexpr ValueType operator*(Frame<U> f) const noexcept;

private:
    //! ゼロ除算しないように
    static_assert(cBaseFPS > cZero<ValueType>);

    ValueType mValue = cOne<ValueType> / cBaseFPS; //!< 1 フレームあたりの秒数です。
};
//------------------------------------------------------------------------------
/*!
 *  @brief エイリアス
 */
//------------------------------------------------------------------------------
using FrameTimef  = FrameTime<float>;
using FrameTimed  = FrameTime<double>;
using FrameTimeld = FrameTime<long double>;
//------------------------------------------------------------------------------
/*! 
 *  @} 
 */
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/FrameTime.hpp"