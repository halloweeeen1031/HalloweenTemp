//------------------------------------------------------------------------------
/*! @file
 *  @brief      コンセプト定義
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// std
#include <concepts>
#include <type_traits>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  @brief  算術型であることを表すコンセプトです。
 *  @tparam T 算術型
 */
template<typename T>
concept Arithmetics = std::is_arithmetic_v<T>;
/*!
 *  @brief  トリビアルコピー可能であることを表すコンセプトです。
 *  @tparam T トリビアルコピー可能な型
 */
template<typename T>
concept TriviallyConstructible = std::is_trivially_constructible_v<T>;
//------------------------------------------------------------------------------
} // namespace halloween
//------------------------------------------------------------------------------