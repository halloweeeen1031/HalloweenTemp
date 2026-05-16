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
template<std::integral T>
class Damage final
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr Damage() = default;

    /*!
     *  @brief     コンストラクタです。
     *  @param[in] value ダメージ量
     */
    explicit constexpr Damage(T value)
        : mValue(std::max<T>(value, 0))
    {
        assert(value() >= 0 && "Damage must be non-negative.");
    }

public:
    /*!
     *  @brief  現在のダメージ量を取得します。
     *  @return 現在のダメージ量を返します。
     */
    constexpr T value() const noexcept
    {
        return mValue;
    }

public:
    /*!
     *  @brief     三方比較演算子です。
     *  @param[in] other 比較対象
     *  @return    比較結果を返します。。
     */
    constexpr auto operator<=>(const Damage<T>& other) const noexcept = default;

private:
    T mValue{0}; //! ダメージ量
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
//------------------------------------------------------------------------------
using Damages32 = Damage<s32>;
using Damageu64 = Damage<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------