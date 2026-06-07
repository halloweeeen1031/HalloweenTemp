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
#include "RPG/ValueObject/AttributeIntegerMixin.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<std::integral T>
class Damage final : public AttributeIntegerMixin<T, Damage<T>>
{
    //! エイリアス
    using Super = AttributeIntegerMixin<T, Damage<T>>;
    using Self  = Damage<T>;

public:
    /*!
     *  @brief     コンストラクタです。
     *  @param[in] damage ダメージ
     */
    explicit constexpr Damage(T damage)
        : Super(damage)
    {
    }
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
//------------------------------------------------------------------------------
using DmgS8  = Damage<s8>;
using DmgS16 = Damage<s16>;
using DmgS32 = Damage<s32>;
using DmgS64 = Damage<s64>;
using DmgU8  = Damage<u8>;
using DmgU16 = Damage<u16>;
using DmgU32 = Damage<u32>;
using DmgU64 = Damage<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------