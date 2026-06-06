//------------------------------------------------------------------------------
/*! @file
 *  @brief      範囲ありステータス値の共通機能
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "RPG/ValueObject/RangeAttributeMixin.h"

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
constexpr T RangeAttributeMixin<T, Derived>::current() const noexcept
{
    return mCurrent;
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr T RangeAttributeMixin<T, Derived>::max() const noexcept
{
    return mMax;
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
template<std::floating_point U>
constexpr U RangeAttributeMixin<T, Derived>::ratio() const noexcept
{
    return static_cast<U>(current()) / static_cast<U>(max());
}
//------------------------------------------------------------------------------
/*!
 *  判定
 */
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr bool RangeAttributeMixin<T, Derived>::isZero() const noexcept
{
    return Math::isZero(current());
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr bool RangeAttributeMixin<T, Derived>::isMax() const noexcept
{
    return Math::isEqual(current(), max());
}
//------------------------------------------------------------------------------
/*!
 *  演算子のオーバーライド
 */
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr bool RangeAttributeMixin<T, Derived>::operator==(const Self& other) const noexcept
{
    return Math::isEqual(current(), other.current());
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr auto RangeAttributeMixin<T, Derived>::operator<=>(const Self& other) const noexcept
{
    return current() <=> other.current();
}
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ
 */
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr RangeAttributeMixin<T, Derived>::RangeAttributeMixin(T max_val)
    : mMax{Math::max(max_val, Math::cOne)}
{
    assert((max_val > Math::cZero) && "val must be greater than zero.");

    mCurrent = mMax;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr void RangeAttributeMixin<T, Derived>::setCurrent_(T value) noexcept
{
    mCurrent = Math::clamp(value, Math::cZero, max());
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr Derived& RangeAttributeMixin<T, Derived>::derived_() noexcept
{
    static_assert(std::derived_from<Derived, Self>, "Derived must derive from RangeAttributeMixin.");

    auto* derived = static_cast<Derived*>(this);
    return *derived;
}
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
constexpr const Derived& RangeAttributeMixin<T, Derived>::derived_() const noexcept
{
    static_assert(std::derived_from<Derived, Self>, "Derived must derive from RangeAttributeMixin.");

    const auto* derived = static_cast<const Derived*>(this);
    return *derived;
}
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------