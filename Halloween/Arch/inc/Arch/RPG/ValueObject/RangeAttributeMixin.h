//------------------------------------------------------------------------------
/*! @file
 *  @brief      範囲ありステータス値の共通機能
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Attribute.h"
#include "Core/Concept.h"
#include "Math/Math.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
class RangeAttributeMixin
{
    //! エイリアス
    using Self = RangeAttributeMixin<T, Derived>;

public:
    //! 値の型
    using ValueType = T;

public:
    /*!
     *  @brief  現在値を取得します。
     *  @return 現在値を返します。
     */
    HW_NODISCARD constexpr T current() const noexcept;

    /*!
     *  @brief  最大値を取得します。
     *  @return 最大値を返します。
     */
    HW_NODISCARD constexpr T max() const noexcept;

    /*!
     *  @brief  現在値の比率を取得します。
     *  @return 最大値に対する現在値の比率を返します。
     */
    template<std::floating_point U>
    HW_NODISCARD constexpr U ratio() const noexcept;

public:
    /*!
     *  @brief  現在値がゼロか取得します。
     *  @return 現在値がゼロの場合は true 、それ以外の場合は false を返します。
     */
    HW_NODISCARD constexpr bool isZero() const noexcept;

    /*!
     *  @brief  現在値が最大値か取得します。
     *  @return 現在値が最大値の場合は true 、それ以外の場合は false を返します。
     */
    HW_NODISCARD constexpr bool isMax() const noexcept;

public:
    /*!
     *  @brief     比較演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象と等しい場合は true 、それ以外の場合は false を返します。
     *  @details   現在値を比較します。
     */
    HW_NODISCARD constexpr bool operator==(const Self& other) const noexcept;

    /*!
     *  @brief     三方比較演算子です。
     *  @param[in] other 比較対象
     *  @return    比較結果を返します。
     *  @details   現在値を比較します。
     */
    HW_NODISCARD constexpr auto operator<=>(const Self& other) const noexcept;

protected:
    /*!
     *  @brief コンストラクタです。
     *  @param[in] max_val 最大値
     */
    explicit constexpr RangeAttributeMixin(T max_val);

    /*!
     *  @brief デストラクタです。
     */
    ~RangeAttributeMixin() = default;

protected:
    /*!
     *  @brief     現在値を設定します。
     *  @param[in] value 設定する現在値
     */
    constexpr void setCurrent_(T value) noexcept;

protected:
    /*!
     *  @brief  派生クラスへの参照を取得します。
     *  @return 派生クラスへの参照を返します。
     */
    constexpr Derived& derived_() noexcept;

    /*!
     *  @brief  派生クラスへの参照を取得します。
     *  @return 派生クラスへの参照を返します。
     */
    constexpr const Derived& derived_() const noexcept;

private:
    //! 算術演算
    using Math = math::Math<T>;

private:
    const T mMax{Math::cZero};      //! 最大値
    T       mCurrent{Math::cZero};  //! 現在値
};
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------
#include "RPG/ValueObject/RangeAttributeMixin.hpp"