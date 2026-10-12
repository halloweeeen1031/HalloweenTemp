//------------------------------------------------------------------------------
//! @file
//! @brief     逆ポーランド記法で使用する char 型トークンです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Algorithm/OperandChar.h"

// std
#include <cassert>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
constexpr bool OperandChar::InRange(const ValueType token) noexcept
{
    const bool in_range = (token >= cMin) && (token <= cMax);
    return in_range;
}
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群
 */
//------------------------------------------------------------------------------
constexpr OperandChar::OperandChar(const ValueType value) noexcept
    : Super()
    , mOperand{toOperand_(value)}
{
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
constexpr OperandChar::ValueType OperandChar::get() const noexcept
{
    const ValueType value = static_cast<ValueType>(mOperand) + cMin;
    return value;
}
//------------------------------------------------------------------------------
/*!
 *  四則演算関数群
 */
//------------------------------------------------------------------------------
constexpr OperandChar::Result OperandChar::add(const OperandChar token) const noexcept
{
    if (const NumericType result = (mOperand + token.mOperand); inRange_(result))
    {
        return toToken_(result);
    }
    return std::nullopt;
}
//------------------------------------------------------------------------------
constexpr OperandChar::Result OperandChar::sub(const OperandChar token) const noexcept
{
    if (const NumericType result = (mOperand - token.mOperand); inRange_(result))
    {
        return toToken_(result);
    }
    return std::nullopt;
}
//------------------------------------------------------------------------------
constexpr OperandChar::Result OperandChar::mul(const OperandChar token) const noexcept
{
    if (const NumericType result = (mOperand * token.mOperand); inRange_(result))
    {
        return toToken_(result);
    }
    return std::nullopt;
}
//------------------------------------------------------------------------------
constexpr OperandChar::Result OperandChar::div(const OperandChar token) const noexcept
{
    if (token.mOperand == cMinOperand)
    {
        // 0 除算を行わないように
        return std::nullopt;
    }

    const NumericType result = (mOperand / token.mOperand);
    return toToken_(result);
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
constexpr bool OperandChar::inRange_(const NumericType operand) noexcept
{
    const bool in_range = (operand >= cMinOperand) && (operand <= cMaxOperand);
    return in_range;
}
//------------------------------------------------------------------------------
constexpr OperandChar::NumericType OperandChar::toOperand_(const ValueType code) noexcept
{
    assert(InRange(code) && "value は '0'～'9' の範囲内に収めてください。");

    return static_cast<NumericType>(code - cMin);
}
//------------------------------------------------------------------------------
constexpr OperandChar OperandChar::toToken_(const NumericType operand) noexcept
{
    return OperandChar{static_cast<ValueType>(operand + cMin)};
}
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------