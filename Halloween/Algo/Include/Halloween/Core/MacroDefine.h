//------------------------------------------------------------------------------
//! @file
//! @brief     マクロ定義です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Core/AlgoUtil.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  @brief コピーを禁止にするためのマクロです。
 *  @param[in] class_name クラス名です。
 */
#define ALGO_NOCOPYABLE(class_name)                         \
    private:                                                \
        class_name(const class_name&) = delete;             \
        class_name& operator=(const class_name&) = delete
//------------------------------------------------------------------------------
/*!
 *  @brief ムーブを禁止にするためのマクロです。
 *  @param[in] class_name クラス名です。
 */
#define ALGO_NOMOVABLE(class_name)                      \
    private:                                            \
        class_name(class_name&&) = delete;              \
        class_name& operator=(class_name&&) = delete
//------------------------------------------------------------------------------
/*!
 *  @brief 静的クラスにするためのマクロです。
 *  @param[in] class_name クラス名です。
 */
#define ALGO_STATIC_CLASS(class_name)   \
    private:                            \
        class_name() = default
//------------------------------------------------------------------------------
/*!
 *  @brief [[nodiscard]] 属性を付与するためのマクロです。
 * 
 *  [[[nodiscard]]属性 [P0189R1] - cpprefjp C++日本語リファレンス](https://cpprefjp.github.io/lang/cpp17/nodiscard.html)
 */
#define ALGO_NODISCARD [[nodiscard]]
//------------------------------------------------------------------------------
/*!
 *  @brief new 演算子のデフォルトアライメントを取得するためのマクロです。
 */
#define ALGO_DEFAULT_NEW_ALIGNMENT __STDCPP_DEFAULT_NEW_ALIGNMENT__
//------------------------------------------------------------------------------
/*!
 *  @brief const オーバーロードを呼び出し、戻り値の const を除去して取得するためのマクロです。
 *  
 *  @param[in] ... const メンバ関数の呼び出しです。
 */
#define ALGO_AS_NONCONST(...)                                                       \
    ::halloween::util::AlgoUtil::InvokeAsNonConst(this, [&](const auto* p_self) {   \
        return p_self->__VA_ARGS__;                                               \
    })
//------------------------------------------------------------------------------
} // namespace halloween
//------------------------------------------------------------------------------