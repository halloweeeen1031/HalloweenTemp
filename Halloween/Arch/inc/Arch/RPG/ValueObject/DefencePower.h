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
template<std::unsigned_integral T>
class DefencePower final : public AttributeIntegerMixin<T, DefencePower<T>>
{
    //! エイリアス
    using Super = AttributeIntegerMixin<T, DefencePower<T>>;
    using Self  = DefencePower<T>;

public:
    /*!
     *  @brief     コンストラクタです。
     *  @param[in] defence_power 防御力
     */
    explicit constexpr DefencePower(T defence_power)
        : Super(defence_power)
    {
    }
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
//------------------------------------------------------------------------------
using DefU8  = DefencePower<u8>;
using DefU16 = DefencePower<u16>;
using DefU32 = DefencePower<u32>;
using DefU64 = DefencePower<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------