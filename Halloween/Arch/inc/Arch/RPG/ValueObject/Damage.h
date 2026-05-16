//------------------------------------------------------------------------------
/*! @file
 *  @brief      ダメージ値オブジェクト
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
#include <compare>
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<std::unsigned_integral T>
class Damage final
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr Damage() = default;

    /*!
     *  @brief     コンストラクタです。
     *  @param[in] damage ダメージ量
     */
    explicit constexpr Damage(T damage)
        : mValue{damage}
    {
        assert(damage >= 0 && "damage must be non negative.");
    }

public:
    /*!
     *  @brief  現在のダメージ量を取得します。
     *  @return 現在のダメージ量を返します。
     */
    [[nodiscard]]
    constexpr T value() const noexcept
    {
        return mValue;
    }

public:
    /*!
     *  @brief     三方比較演算子です。
     *  @param[in] other 比較対象
     *  @return    比較結果を返します。
     */
    [[nodiscard]]
    constexpr auto operator<=>(const Damage& other) const noexcept = default;

private:
    T mValue{0}; //! ダメージ量
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
//------------------------------------------------------------------------------
using Damageu8  = Damage<u8>;
using Damageu16 = Damage<u16>;
using Damageu32 = Damage<u32>;
using Damageu64 = Damage<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------