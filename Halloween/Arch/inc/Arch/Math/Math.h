//------------------------------------------------------------------------------
/*! @file
 *  @brief      算術共通処理
 *  @author     Halloween
 *  @copyright  (C) Halloween
 *  
 *  https://dexall.co.jp/articles/?p=2028#i-9
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Concept.h"
#include "Core/Macro.h"

// std
#include <limits>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
template<Arithmetics T>
class Math final
{
    HW_STATIC_CLASS(Math);

public:
    /*!
     *  @brief イプシロン (許容誤差) を表す定数です。
     */
    static constexpr auto epsilon = std::numeric_limits<T>::epsilon();

public:
    /*!
     *  @brief     2 つの値が等しいか取得します。
     *  @param[in] a 比較対象の値
     *  @param[in] b 比較対象の値
     *  @param[in] e 許容誤差
     *  @return    2 つの値が等しい場合は true 、それ以外の場合は false を返します。
     *  @details   整数型の場合は、単純な等値比較を行います。
     */
    static constexpr bool isEqual(T a, T b, T e = epsilon) noexcept;
};
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Math.hpp"