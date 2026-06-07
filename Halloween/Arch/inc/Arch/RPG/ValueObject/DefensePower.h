//------------------------------------------------------------------------------
/*! @file
 *  @brief      防御力値オブジェクト
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Alias.h"
#include "RPG/ValueObject/AttributeIntegerMixin.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<std::integral T>
class DefensePower final : public AttributeIntegerMixin<T, DefensePower<T>>
{
    //! エイリアス
    using Super = AttributeIntegerMixin<T, DefensePower<T>>;
    using Self  = DefensePower<T>;
public:
    /*!
     *  @brief     コンストラクタです。
     *  @param[in] defence_power 防御力
     */
    explicit constexpr DefensePower(T defence_power)
        : Super(defence_power)
    {
    }
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
//------------------------------------------------------------------------------
using DefS8  = DefensePower<s8>;
using DefS16 = DefensePower<s16>;
using DefS32 = DefensePower<s32>;
using DefS64 = DefensePower<s64>;
using DefU8  = DefensePower<u8>;
using DefU16 = DefensePower<u16>;
using DefU32 = DefensePower<u32>;
using DefU64 = DefensePower<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------