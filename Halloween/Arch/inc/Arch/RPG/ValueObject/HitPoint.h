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
#include "RPG/ValueObject/Damage.h"

// std
#include <algorithm>
#include <cassert>
#include <concepts>
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<std::unsigned_integral T>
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
        assert(max_hp > 0 && "max hp must be greater than 0.");
    }

public:
    /*!
     *  @brief  現在の HP を取得します。
     *  @return 現在の HP を返します。
     */
    [[nodiscard]]
    constexpr T value() const noexcept
    {
        return mCurrent;
    }

    /*!
     *  @brief  最大 HP を取得します。
     *  @return 最大 HP を返します。
     */
    [[nodiscard]]
    constexpr T max() const noexcept
    {
        return mMax;
    }

    /*!
     *  @brief  現在の HP の割合を取得します。
     *  @return 最大 HP に対する現在の HP の割合を返します。
     */
    [[nodiscard]]
    constexpr f32 rate() const noexcept
    {
        return ToF32(value()) / ToF32(max());
    }

public:
    /*!
     *  @brief     ダメージを適用します。
     *  @param[in] damage ダメージ
     *  @return    ダメージを適用した自身の参照を返します。
     */
    constexpr HitPoint& apply(const Damage<T>& damage) noexcept
    {
        // NOTE() アンダーフロー対策
        const T damage_val = std::min<T>(damage.value(), value());

        mCurrent -= damage_val;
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
     *  @brief  HP が最大値か取得します。
     *  @return HP が最大値の場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]]
    constexpr bool isMax() const noexcept
    {
        const bool is_max{value() == max()};
        return is_max;
    }

public:
    /*!
     *  @brief     - 演算子です。
     *  @param[in] damage ダメージ
     *  @return    ダメージを適用した HP を返します。
     */
    [[nodiscard]]
    constexpr HitPoint operator-(const Damage<T>& damage) const noexcept
    {
        HitPoint<T> result{*this};
        {
            result.apply(damage);
        }
        return result;
    }

    /*!
     *  @brief     -= 演算子です。
     *  @param[in] damage ダメージ
     *  @return    ダメージを適用した自身の参照を返します。
     */
    constexpr HitPoint& operator-=(const Damage<T>& damage) noexcept
    {
        return apply(damage);
    }

public:
    /*!
     *  @brief     == 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象と等しい場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]]
    constexpr bool operator==(const HitPoint& other) const noexcept
    {
        return value() == other.value();
    }

    /*!
     *  @brief     != 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象と等しくない場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]]
    constexpr bool operator!=(const HitPoint& other) const noexcept
    {
        return !(*this == other);
    }

    /*!
     *  @brief     < 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象より小さい場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]]
    constexpr bool operator<(const HitPoint& other) const noexcept
    {
        return value() < other.value();
    }

    /*!
     *  @brief     <= 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象以下の場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]]
    constexpr bool operator<=(const HitPoint& other) const noexcept
    {
        return value() <= other.value();
    }

    /*!
     *  @brief     > 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象より大きい場合は true 、それ以外の場合は false を返します。
     */
    constexpr bool operator>(const HitPoint& other) const noexcept
    {
        return !(*this <= other);
    }

    /*!
     *  @brief     >= 演算子です。
     *  @param[in] other 比較対象
     *  @return    比較対象以上の場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]]
    constexpr bool operator>=(const HitPoint& other) const noexcept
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
using HPu8  = HitPoint<u8>;
using HPu16 = HitPoint<u16>;
using HPu32 = HitPoint<u32>;
using HPu64 = HitPoint<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------