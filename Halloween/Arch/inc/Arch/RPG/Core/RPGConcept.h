//------------------------------------------------------------------------------
/*! @file
 *  @brief      RPG 用コンセプト定義
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Concept.h"
#include "RPG/ValueObject/AttributeMixin.h"
#include "RPG/ValueObject/RangeAttributeMixin.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
/*!
 *  @brief  ステータス値型であることを表すコンセプトです。
 *  @tparam T 算術型
 */
template<typename T>
concept Attribute = std::derived_from<T, AttributeMixin<typename T::ValueType, T>>;
//------------------------------------------------------------------------------
/*!
 *  @brief  範囲ありステータス値型であることを表すコンセプトです。
 *  @tparam T 算術型
 */
template<typename T>
concept RangeAttribute = std::derived_from<T, RangeAttributeMixin<typename T::ValueType, T>>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------