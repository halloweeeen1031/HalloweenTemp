//------------------------------------------------------------------------------
//! @file
//! @brief     逆ポーランド記法です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Algorithm/OperandChar.h"
#include "Halloween/Container/DynamicStack.h"

// std
#include <cstddef>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  @brief 逆ポーランド記法です。
 */
class ReversePolishNotation final
{
public:
    /*!
     *  オペランドや演算子の型です。
     */
    using Token = char;

public:
    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in] max_token_num トークンの最大数です。
     */
    explicit ReversePolishNotation(std::size_t max_token_num) noexcept;

public:
    /*!
     *  @brief トークンを追加します。
     * 
     *  @param[in] token 追加するトークンです。
     */
    void push(Token token) noexcept;

    /*!
     *  @brief 評価を取得します。
     * 
     *  @return 最終的な評価結果を返します。
     * 
     *  評価に失敗した場合は、nullopt を返します。
     */
    OperandChar::Result evaluate() const noexcept;

private:
    /*!
     *  @brief スタックの先頭要素を取り出します。
     * 
     *  @return 取り出した先頭要素を返します。
     * 
     *  @pre スタックの要素数は 1 つ以上である必要があります。
     */
    OperandChar extractTop_() noexcept;

private:
    container::DynamicStack<Token> mTokens{}; //!< 評価するトークンです。
};
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------