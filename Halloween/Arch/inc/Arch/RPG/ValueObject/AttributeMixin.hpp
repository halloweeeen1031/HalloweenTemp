//------------------------------------------------------------------------------
/*! @file
 *  @brief      ステータス値の共通機能
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "RPG/ValueObject/AttributeMixin.h"

// std
#include <cassert>
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr T AttributeMixin<T, Derived>::value() const noexcept
{
    return mValue;
}
//------------------------------------------------------------------------------
/*!
 *  算術演算子のオーバーライド
 */
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr Derived& AttributeMixin<T, Derived>::operator*=(T mul) noexcept
{
    assert((mul >= Math::cZero) && "multiplier must be non negative.");

    if (mul <= Math::cZero) HW_UNLIKELY
    {
        mValue = Math::cZero;
    }
    else if (const auto val = (Math::cMax / mul); mValue > val) HW_UNLIKELY
    {
        // 取りうる最大値を超えないように制限
        mValue = Math::cMax;
    }
    else HW_LIKELY
    {
        mValue *= mul;
    }
    return derived_();
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr Derived AttributeMixin<T, Derived>::operator*(T mul) const noexcept
{
    Derived result{derived_()};
    {
        result *= mul;
    }
    return result;
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr Derived& AttributeMixin<T, Derived>::operator/=(T div) noexcept
{    
    assert(!(Math::isZero(div)) && "divisor must be greater than 0.");

    if (!(Math::isZero(div))) HW_LIKELY
    {
        mValue /= div;
    }
    return derived_();
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr Derived AttributeMixin<T, Derived>::operator/(T div) const noexcept
{
    Derived result{derived_()};
    {
        result /= div;
    }
    return result;
}
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ
 */
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr AttributeMixin<T, Derived>::AttributeMixin(T val)
    : mValue{Math::max(val, Math::cZero)}
{
    assert((val >= Math::cZero) && "value must be non negative.");
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr T* AttributeMixin<T, Derived>::valuePtr_() noexcept
{
    return &mValue;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr Derived& AttributeMixin<T, Derived>::derived_() noexcept
{
    auto* derived = static_cast<Derived*>(this);
    return *derived;
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr const Derived& AttributeMixin<T, Derived>::derived_() const noexcept
{
    const auto* derived = static_cast<const Derived*>(this);
    return *derived;
}
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------