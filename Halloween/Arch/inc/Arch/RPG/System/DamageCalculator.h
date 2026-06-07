//------------------------------------------------------------------------------
/*! @file
 *  @brief      ダメージ計算
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "RPG/ValueObject/AttackPower.h"
#include "RPG/ValueObject/DefensePower.h"
#include "RPG/ValueObject/Damage.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<Arithmetics T>
class DamageCalculator final
{
    HW_STATIC_CLASS(DamageCalculator);

public:
    /*!
     *  @brief     ダメージ計算
     *  @param[in] attack_power  攻撃力
     *  @param[in] defense_power 防御力
     *  @return    適用するダメージを返します。
     */
    HW_NODISCARD static constexpr Damage<T> calc(AttackPower<T>  atk, 
                                                 DefensePower<T> def) noexcept;
};
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------
#include "RPG/System/DamageCalculator.hpp"