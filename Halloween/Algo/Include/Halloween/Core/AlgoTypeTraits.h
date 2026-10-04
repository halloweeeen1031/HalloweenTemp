//------------------------------------------------------------------------------
//! @file
//! @brief     Algo 型特性です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// std
#include <type_traits>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*
 *  @brief 型 T の const 修飾子を付与したポインタ型を定義します。
 *  
 *  @tparam T 型です。
 */
template<typename T>
using AddConstPointee = std::add_pointer_t<std::add_const_t<std::remove_pointer_t<T>>>;
//------------------------------------------------------------------------------
/*
 *  @brief 型 T の const 修飾子を除去したポインタ型を定義します。
 *
 *  @tparam T 型です。
 */
template<typename T>
using RemoveConstPointee = std::add_pointer_t<std::remove_const_t<std::remove_pointer_t<T>>>;
//------------------------------------------------------------------------------
/*
 *  @brief 型 T の const 修飾子を付与した参照型を定義します。
 *
 *  @tparam T 型です。
 */
template<typename T>
using AddConstReferent = std::add_lvalue_reference_t<std::add_const_t<std::remove_reference_t<T>>>;
//------------------------------------------------------------------------------
/*
 *  @brief 型 T の const 修飾子を除去した参照型を定義します。
 *
 *  @tparam T 型です。
 */
template<typename T>
using RemoveConstReferent = std::add_lvalue_reference_t<std::remove_const_t<std::remove_reference_t<T>>>;
//------------------------------------------------------------------------------
} // namespace halloween
//------------------------------------------------------------------------------