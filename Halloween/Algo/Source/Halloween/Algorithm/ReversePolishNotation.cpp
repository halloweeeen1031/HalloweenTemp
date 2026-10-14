//------------------------------------------------------------------------------
//! @file
//! @brief     逆ポーランド記法です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "Halloween/Algorithm/ReversePolishNotation.h"

// algo
#include "Halloween/Algorithm/OperandChar.h"
#include "Halloween/Algorithm/OperatorChar.h"

// std
#include <cassert>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
ReversePolishNotation::ReversePolishNotation(const std::size_t max_token_num) noexcept
    : mTokens{max_token_num}
{
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void ReversePolishNotation::push(const Token token) noexcept
{
    if (OperandChar::InRange(token))
    {
        // オペランドを追加
        mTokens.push(token);

        return;
    }

    if (!(OperatorChar::InRange(token)) || (mTokens.size() < 2))
    {
        // 四則演算ができないため
        return;
    }

    OperandChar::Result result{};

    const auto rhs = extractTop_();
    const auto lhs = extractTop_();

    // 四則演算を行う
    if (const OperatorChar op{token}; op.isAddition())
    {
        result = lhs + rhs;
    }
    else if (op.isSubtraction())
    {
        result = lhs - rhs;
    }
    else if (op.isMultiplication())
    {
        result = lhs * rhs;
    }
    else if (op.isDivision())
    {
        result = lhs / rhs;
    }

    if (!result)
    {
        // 演算結果が不正だった
        return;
    }

    mTokens.push(result->value());
}
//------------------------------------------------------------------------------
OperandChar::Result ReversePolishNotation::evaluate() const noexcept
{
    if ( mTokens.isEmpty() )
    {
        return std::nullopt;
    }
    return OperandChar{*(mTokens.top())};
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
OperandChar ReversePolishNotation::extractTop_() noexcept
{
    assert(!(mTokens.isEmpty()) && "取り出すトークンがありません。");

    const OperandChar operand{*(mTokens.top())};
    {
        mTokens.pop();
    }
    return operand;
}
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------