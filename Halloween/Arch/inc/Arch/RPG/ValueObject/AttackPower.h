//------------------------------------------------------------------------------
/*! @file
 *  @brief      攻撃力値オブジェクト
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
#include <cmath>
#include <concepts>
#include <compare>
#include <limits>
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<std::unsigned_integral T>
class AttackPower final
{
public:
    /*!
     *  @brief     コンストラクタです。
     *  @param[in] attack_power 攻撃力
     */
    explicit constexpr AttackPower(T attack_power)
        : mValue{attack_power}
    {
        assert(attack_power >= cZero<> && "Attack power must be non-negative.");
    }

public:
    /*!
     *  @brief  現在の攻撃力を取得します。
     *  @return 現在の攻撃力を返します。
     */
    [[nodiscard]] constexpr T value() const noexcept
    {
        return mValue;
    }

public:
    /*!
     *  @brief     * 演算子です。
     *  @param[in] mul 乗数
     *  @return    乗算された攻撃力を返します。
     */
    [[nodiscard]] constexpr AttackPower operator*(T mul) const noexcept
    {
        AttackPower result{*this};
        {
            result *= mul;
        }
        return result;
    }

    /*!
     *  @brief     *= 演算子です。
     *  @param[in] mul 乗数
     *  @return    乗算された自身の参照を返します。
     */
    constexpr AttackPower& operator*=(T mul) noexcept
    {
        if (const T val{static_cast<T>(cMax<> / std::max(mul, cOne<>))}; mValue > val)
        {
            // 取りうる最大値を超えないように制限
            mValue = cMax<>;
            return (*this);
        }

        mValue *= mul;
        return (*this);
    }

    /*!
     *  @brief     / 演算子です。
     *  @param[in] div 除数
     *  @return    除算された攻撃力を返します。
     */
    [[nodiscard]] constexpr AttackPower operator/(T div) const noexcept
    {
        AttackPower result{*this};
        {
            result /= div;
        }
        return result;
    }

    /*!
     *  @brief     /= 演算子です。
     *  @param[in] div 除数
     *  @return    除算された自身の参照を返します。
     */
    constexpr AttackPower& operator/=(T div) noexcept
    {
        assert((div > cZero<>) && "divisor must be greater than 0.");
        if (div == cZero<>)
        {
            // 最小値として扱う
            mValue = cZero<>;
            return (*this);
        }

        mValue /= div;
        return (*this);
    }

public:
    /*!
     *  @brief     * 演算子です。
     *  @tparam    U   乗数の型
     *  @param[in] mul 乗数
     *  @return    乗算された攻撃力を返します。
     *  @details   乗算の結果は四捨五入されます。
     */
    template<std::floating_point U>
    [[nodiscard]] AttackPower operator*(U mul) const noexcept
    {
        AttackPower result{*this};
        {
            result *= mul;
        }
        return result;
    }

    /*!
     *  @brief     *= 演算子です。
     *  @tparam    U   乗数の型
     *  @param[in] mul 乗数
     *  @return    乗算された自身の参照を返します。
     *  @details   乗算の結果は四捨五入されます。
     */
    template<std::floating_point U>
    AttackPower& operator*=(U mul) noexcept
    {
        assert(!(std::isnan(mul)) && "multiplier must not be NaN.");
        assert(!(std::isinf(mul)) && "multiplier must be finite.");
        assert((mul >= cZero<U>) && "multiplier must be non negative.");
        
        // 不正値は一律攻撃力 0 として扱う
        if (std::isnan(mul) || std::isinf(mul) || (mul < cZero<U>))
        {
            mValue = cZero<T>;
            return (*this);
        }
        
        if (const f64 result{std::round(ToF64(value()) * ToF64(mul))};
            result <= ToF64(cMax<>))
        {
            mValue = static_cast<T>(result);
            return (*this);
        }

        // 取りうる最大値を超えないように制限
        mValue = cMax<>;
        return (*this);
    }

    /*!
     *  @brief     / 演算子です。
     *  @tparam    U   除数の型
     *  @param[in] div 除数
     *  @return    除算された攻撃力を返します。
     *  @details   除算の結果は四捨五入されます。
     */
    template<std::floating_point U>
    [[nodiscard]]
    AttackPower operator/(U div) const noexcept
    {
        assert(div > cZero<U> && "divisor must be greater than 0.");

        return (*this) * (cOne<U> / div);
    }

    /*!
     *  @brief     /= 演算子です。
     *  @tparam    U   除数の型
     *  @param[in] div 除数
     *  @return    除算された自身の参照を返します。
     *  @details   除算の結果は四捨五入されます。
     */
    template<std::floating_point U>
    AttackPower& operator/=(U div) noexcept
    {
        assert(div > cZero<U> && "divisor must be greater than 0.");

        (*this) *= (cOne<U> / div);
        return (*this);
    }

    /*!
     *  @brief     三方比較演算子です。
     *  @param[in] other 比較対象
     *  @return    比較結果を返します。
     */
    [[nodiscard]]
    constexpr auto operator<=>(const AttackPower& other) const noexcept = default;

private:
    //! 最大値を表す
    template<typename U = T>
    static constexpr auto cMax = std::numeric_limits<U>::max();

    //! 0 を表す
    template<typename U = T>
    static constexpr auto cZero = static_cast<U>(0);

    //! 1 を表す
    template<typename U = T>
    static constexpr auto cOne = static_cast<U>(1);

private:
    T mValue{0}; //! 攻撃力
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
//------------------------------------------------------------------------------
using AtkU8  = AttackPower<u8>;
using AtkU16 = AttackPower<u16>;
using AtkU32 = AttackPower<u32>;
using AtkU64 = AttackPower<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------