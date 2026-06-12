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
    if (mul < Math::cZero) HW_UNLIKELY
    {
        assert(false && "mul must be non negative.");
        return derived_();
    }

    if (Math::isZero(mul)) HW_UNLIKELY
    {
        mValue = Math::cZero;
        return derived_();
    }

    if (const auto val = (Math::cMax / mul); mValue > val) HW_UNLIKELY
    {
        // 取りうる最大値を超えないように制限
        mValue = Math::cMax;
        return derived_();
    }

    mValue *= mul;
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
    if (div <= Math::cZero) HW_UNLIKELY
    {
        assert(false && "div must be greater than 0.");
        return derived_();
    }

    mValue /= div;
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
    assert((val >= Math::cZero) && "val must be non negative.");
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr void AttributeMixin<T, Derived>::setValue_(T val) noexcept
{
    assert((val >= Math::cZero) && "val must be non negative.");

    mValue = Math::max(val, Math::cZero);
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr Derived& AttributeMixin<T, Derived>::derived_() noexcept
{
    static_assert(std::derived_from<Derived, Self>, "Derived must derive from AttributeMixin.");

    auto* derived = static_cast<Derived*>(this);
    return *derived;
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr const Derived& AttributeMixin<T, Derived>::derived_() const noexcept
{
    static_assert(std::derived_from<Derived, Self>, "Derived must derive from AttributeMixin.");

    const auto* derived = static_cast<const Derived*>(this);
    return *derived;
}
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------