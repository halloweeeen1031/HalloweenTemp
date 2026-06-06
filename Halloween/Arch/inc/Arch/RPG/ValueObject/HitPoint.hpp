//------------------------------------------------------------------------------
/*! @file
 *  @brief      HP 値オブジェクト
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Math/Math.h"
#include "RPG/ValueObject/HitPoint.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr HitPoint<T>& HitPoint<T>::apply(const Damage<T>& damage) noexcept
{
    // アンダーフロー対策
    if (Super::current() < damage.value())
    {
        Super::setCurrent_(math::Math<T>::cZero);
        return *this;
    }

    Super::setCurrent_(Super::current() - damage.value());
    return *this;
}
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr HitPoint<T>::Self& HitPoint<T>::operator-=(const Damage<T>& damage) noexcept
{
    return apply(damage);
}
//------------------------------------------------------------------------------
template<Arithmetics T>
constexpr HitPoint<T>::Self HitPoint<T>::operator-(const Damage<T>& damage) const noexcept
{
    Self result{*this};
    {
        result.apply(damage);
    }
    return result;
}
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------