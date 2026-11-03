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
    { t.add(t) } noexcept -> std::same_as<std::optional<T>>;
    { t.sub(t) } noexcept -> std::same_as<std::optional<T>>;
    { t.mul(t) } noexcept -> std::same_as<std::optional<T>>;
    { t.div(t) } noexcept -> std::same_as<std::optional<T>>;
    { t.get() } noexcept  -> std::same_as<typename T::ValueType>;
};
//------------------------------------------------------------------------------
/*!
 *  @brief 四則演算子であることを表すコンセプトです。
 *
 *  @tparam T チェックする型です。
 */
template<class T>
concept Operator = requires (const T& t) {
    
    { t.isPlus() } noexcept         -> std::same_as<bool>;
    { t.isMinus() } noexcept        -> std::same_as<bool>;
    { t.isMultipliedBy() } noexcept -> std::same_as<bool>;
    { t.isDividedBy() } noexcept    -> std::same_as<bool>;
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
class TokenA;
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------