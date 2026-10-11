//------------------------------------------------------------------------------
//! @file
//! @brief     逆ポーランド記法で使用するトークンです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// std
#include <concepts>
#include <optional>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  @brief 四則演算を行えるオペランドであることを表すコンセプトです。
 * 
 *  @tparam T チェックする型です。
 */
template<class T>
concept Operand = requires (const T& t) {
    
    // 四則演算を行えるかどうか
    { t.add(t) } -> std::same_as<std::optional<T>>;
    { t.sub(t) } -> std::same_as<std::optional<T>>;
    { t.mul(t) } -> std::same_as<std::optional<T>>;
    { t.div(t) } -> std::same_as<std::optional<T>>;
};
//------------------------------------------------------------------------------
/*!
 *  @brief 逆ポーランド記法で使用するトークンです。
 * 
 *  @tparam T         トークンの値型です。
 *  @tparam IsOperand オペランドか表します。
 *  @tparam Derived   継承先のクラスです。
 */
template<typename T, bool IsOperand, class Derived>
class Token;
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------