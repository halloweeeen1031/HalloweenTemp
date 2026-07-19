//------------------------------------------------------------------------------
/*! @file
 *  @brief      RPG 用 iostream
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Math/Math.h"
#include "RPG/Core/RPGConcept.h"

// std
#include <format>
#include <iostream>
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
/*!
 *  @brief      >> 演算子です。
 *  @param[out] is 入力ストリーム
 *  @param[in]  attribute ステータス値
 *  @return     入力ストリームを返します。
 */
template<typename T>
    requires Attribute<T> || RangeAttribute<T>
std::istream& operator>>(std::istream& is, T& attribute)
{
    auto input_val = math::Math<typename T::ValueType>::cZero; // 入力値

    if (is >> input_val)
    {
        attribute = T{input_val};
    }
    // 想定していない値が入力された
    else
    {
        // エラーフラグをクリア
        is.clear();

        // バッファもクリア
        is.ignore(math::Math<std::streamsize>::cMax, '\n');
    }

    return is;
}
//------------------------------------------------------------------------------
/*!
 *  @brief      << 演算子です。
 *  @param[out] os 出力ストリーム
 *  @param[in]  attribute ステータス値
 *  @return     出力ストリームを返します。
 */
template<Attribute T>
std::ostream& operator<<(std::ostream& os, const T& attribute)
{
    os << attribute.value();
    return os;
}
//------------------------------------------------------------------------------
/*!
 *  @brief      << 演算子です。
 *  @param[out] os 出力ストリーム
 *  @param[in]  attribute 範囲ありステータス値
 *  @return     出力ストリームを返します。
 */
template<RangeAttribute T>
std::ostream& operator<<(std::ostream& os, const T& attribute)
{
    os << std::format("{}/{} ", attribute.current(), attribute.max());
    os << std::format("[{:.2f} %]", attribute.ratio<f32>() * 100.f);
    return os;
}
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------