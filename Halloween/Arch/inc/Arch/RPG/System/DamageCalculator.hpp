//------------------------------------------------------------------------------
/*! @file
 *  @brief      ダメージ計算
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Math/Math.h"
#include "RPG/System/DamageCalculator.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr Damage<T> DamageCalculator<T>::calc(AttackPower<T>  atk, 
                                              DefensePower<T> def) noexcept
{
    if (atk.value() <= def.value())
    {
        // 攻撃力が低いためダメージが発生しない
        return Damage<T>{math::Math<T>::cZero};
    }

    return Damage<T>{atk.value() - def.value()};
}
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------