//------------------------------------------------------------------------------
/*! @file
 *  @brief      HP 値オブジェクト
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Alias.h"

// std
#include <algorithm>
#include <cassert>
#include <concepts>
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<std::integral T>
class HitPoint final
{
public:
    /*!
     *  @brief     コンストラクタです。
     *  @param[in] max_hp 最大 HP
     */
    explicit constexpr HitPoint(T max_hp)
        : mMax(max_hp)
        , mCurrent(max_hp)
    {
        assert(max() > 0 && "Max hp must be greater than 0.");
    }

public:
    /*!
     *  @brief  現在の HP を取得します。
     *  @return 現在の HP を返します。
     */
    constexpr T value() const noexcept
    {
        return mCurrent;
    }

    /*!
     *  @brief  最大 HP を取得します。
     *  @return 最大 HP を返します。
     */
    constexpr T max() const noexcept
    {
        return mMax;
    }

    /*!
     *  @brief  現在の HP の割合を取得します。
     *  @return 最大 HP に対する現在の HP の割合を返します。
     */
    constexpr f32 rate() const noexcept
    {
        assert(max() > 0 && "Max hp must be greater than 0.");

        return ToF32(value()) / ToF32(max());
    }

public:
    /*!
     *  @brief     ダメージを適用します。
     *  @param[in] damage ダメージ量
     *  @return    ダメージを適用した自身の参照を返します。
     */
    constexpr HitPoint& apply(Damage<T> damage) noexcept
    {
        assert(damage >= 0 && "Damage must be non-negative.");

        // NOTE() アンダーフロー対策
        damage = std::min(damage, value());

        mCurrent -= damage;
        return *this;
    }

    /*!
     *  @brief  HP がゼロか取得します。
     *  @return HP がゼロの場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]]
    constexpr bool isZero() const noexcept
    {
        const bool is_zero{value() <= 0};
        return is_zero;
    }

    /*!
     *  @brief  HP が満タンか取得します。
     *  @return HP が満タンの場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]]
    constexpr bool isMax() const noexcept
    {
        const bool is_max{value() == max()};
        return is_max;
    }

public:
    /*!
     *  @brief     == 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象と等しい場合は true 、それ以外の場合は false を返します。
     */
    constexpr bool operator==(const HitPoint<T> other) const noexcept
    {
        return value() == other.value();
    }

    /*!
     *  @brief     != 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象と等しくない場合は true 、それ以外の場合は false を返します。
     */
    constexpr bool operator!=(const HitPoint<T> other) const noexcept
    {
        return !(*this == other);
    }

    /*!
     *  @brief     < 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象より小さい場合は true 、それ以外の場合は false を返します。
     */
    constexpr bool operator<(const HitPoint<T> other) const noexcept
    {
        return value() < other.value();
    }

    /*!
     *  @brief     <= 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象以下の場合は true 、それ以外の場合は false を返します。
     */
    constexpr bool operator<=(const HitPoint<T> other) const noexcept
    {
        return value() <= other.value();
    }

    /*!
     *  @brief     > 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象より大きい場合は true 、それ以外の場合は false を返します。
     */
    constexpr bool operator>(const HitPoint<T> other) const noexcept
    {
        return !(*this <= other);
    }

    /*!
     *  @brief     >= 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象以上の場合は true 、それ以外の場合は false を返します。
     */
    constexpr bool operator>=(const HitPoint<T> other) const noexcept
    {
        return !(*this < other);
    }

private:
    const T mMax{0};     //! 最大 HP
    T       mCurrent{0}; //! 現在 HP
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
//------------------------------------------------------------------------------
using HPs32 = HitPoint<s32>;
using HPu64 = HitPoint<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------