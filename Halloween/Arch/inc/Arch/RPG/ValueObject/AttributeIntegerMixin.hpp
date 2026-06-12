//------------------------------------------------------------------------------
/*! @file
 *  @brief      整数値ステータス値の共通機能
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "RPG/ValueObject/AttributeIntegerMixin.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
/*!
 *  算術演算子のオーバーライド
 */
//------------------------------------------------------------------------------
template<std::integral T, class Derived>
template<std::floating_point U>
constexpr Derived& AttributeIntegerMixin<T, Derived>::operator*=(U mul) noexcept
{
    using MathU = math::Math<U>;

    // 引数が不正値の場合は、そのまま返す
    if (MathU::isNaN(mul)) HW_UNLIKELY
    {
        assert(false && "mul must not be NaN.");
        return Super::derived_();
    }
    if (MathU::isInfinity(mul)) HW_UNLIKELY
    {
        assert(false && "mul must not be infinity.");
        return Super::derived_();
    }
    if (mul < MathU::cZero) HW_UNLIKELY
    {
        assert(false && "mul must be non negative.");
        return Super::derived_();
    }

    auto val = Super::value();
    {
        U result{static_cast<U>(val) * mul};
        {
            result = MathU::round(result);
        }
        val = saturateCast_(result);
    }
    Super::setValue_(val);

    return Super::derived_();
}
//------------------------------------------------------------------------------
template<std::integral T, class Derived>
template<std::floating_point U>
constexpr Derived AttributeIntegerMixin<T, Derived>::operator*(U mul) const noexcept
{
    Derived result{Super::derived_()};
    {
        result *= mul;
    }
    return result;
}
//------------------------------------------------------------------------------
template<std::integral T, class Derived>
template<std::floating_point U>
constexpr Derived& AttributeIntegerMixin<T, Derived>::operator/=(U div) noexcept
{
    using MathU = math::Math<U>;

    // 引数が不正値の場合は、そのまま返す
    if (MathU::isNaN(div)) HW_UNLIKELY
    {
        assert(false && "div must not be NaN.");
        return Super::derived_();
    }
    if (MathU::isInfinity(div)) HW_UNLIKELY
    {
        assert(false && "div must not be infinity.");
        return Super::derived_();
    }
    if (div <= MathU::cZero) HW_UNLIKELY
    {
        assert(false && "div must be greater than 0.");
        return Super::derived_();
    }

    auto val = Super::value();
    {
        U result{static_cast<U>(val) / div};
        {
            result = MathU::round(result);
        }
        val = saturateCast_(result);
    }
    Super::setValue_(val);

    return Super::derived_();
}
//------------------------------------------------------------------------------
template<std::integral T, class Derived>
template<std::floating_point U>
constexpr Derived AttributeIntegerMixin<T, Derived>::operator/(U div) const noexcept
{
    Derived result{Super::derived_()};
    {
        result /= div;
    }
    return result;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<std::integral T, class Derived>
template<std::floating_point From>
constexpr T AttributeIntegerMixin<T, Derived>::saturateCast_(From from) noexcept
{
    using MathFrom = math::Math<From>; // キャスト元
    using MathTo   = math::Math<T>;    // キャスト先

    if (MathFrom::isNaN(from)) HW_UNLIKELY
    {
        // 値として扱えないため
        return MathTo::cZero;
    }
    if (MathFrom::isInfinity(from)) HW_UNLIKELY
    {
        // 無限は最大値/最小値を超えている扱いのため
        return (from > MathFrom::cZero) ? MathTo::cMax : MathTo::cMin;
    }
    if (from > static_cast<From>(MathTo::cMax)) HW_UNLIKELY
    {
        return MathTo::cMax;
    }
    if (from < static_cast<From>(MathTo::cMin)) HW_UNLIKELY
    {
        return MathTo::cMin;
    }
    return static_cast<T>(from);
}
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------