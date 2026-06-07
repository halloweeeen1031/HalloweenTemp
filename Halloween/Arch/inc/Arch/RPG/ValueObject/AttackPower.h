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
#include "RPG/ValueObject/AttributeIntegerMixin.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<std::integral T>
class AttackPower final : public AttributeIntegerMixin<T, AttackPower<T>>
{
    //! エイリアス
    using Super = AttributeIntegerMixin<T, AttackPower<T>>;
    using Self  = AttackPower<T>;

public:
    /*!
     *  @brief     コンストラクタです。
     *  @param[in] attack_power 攻撃力
     */
    explicit constexpr AttackPower(T attack_power)
        : Super(attack_power)
    {
    }
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
//------------------------------------------------------------------------------
using AtkS8  = AttackPower<s8>;
using AtkS16 = AttackPower<s16>;
using AtkS32 = AttackPower<s32>;
using AtkS64 = AttackPower<s64>;
using AtkU8  = AttackPower<u8>;
using AtkU16 = AttackPower<u16>;
using AtkU32 = AttackPower<u32>;
using AtkU64 = AttackPower<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------