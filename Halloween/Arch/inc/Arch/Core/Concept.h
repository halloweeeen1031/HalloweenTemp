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
#include <tuple>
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
//------------------------------------------------------------------------------
/*!
 *  @brief  トリビアルコピー可能であることを表すコンセプトです。
 *  @tparam T トリビアルコピー可能な型
 */
template<typename T>
concept TriviallyCopyable = std::is_trivially_copyable_v<T>;
//------------------------------------------------------------------------------
/*!
 *  @brief  デフォルト構築可能であることを表すコンセプトです。
 *  @tparam T デフォルト構築可能な型
 */
template<typename T>
concept DefaultConstructible = std::is_default_constructible_v<T>;
//------------------------------------------------------------------------------
/*!
 *  @brief  タプルとして見なせる型であることを表すコンセプトです。
 *  @tparam T タプルとして見なせる型
 */
template<typename T>
concept TupleLike = requires 
{
    typename std::tuple_size<std::remove_cvref_t<T>>::type;
};
//------------------------------------------------------------------------------
} // namespace halloween
//------------------------------------------------------------------------------