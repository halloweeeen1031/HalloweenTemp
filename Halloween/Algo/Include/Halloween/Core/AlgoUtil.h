//------------------------------------------------------------------------------
//! @file
//! @brief     Algo ユーティリティです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Core/AlgoConcept.h"
#include "Halloween/Core/AlgoTypeTraits.h"
#include "Halloween/Core/MacroDefine.h"
//------------------------------------------------------------------------------
namespace halloween::util {
//------------------------------------------------------------------------------
class AlgoUtil final
{
    ALGO_STATIC_CLASS(AlgoUtil);

public:
    /*!
     *  @brief const オーバーロードを呼び出し、戻り値の const を除去して取得します。
     * 
     *  int* get(), const int* get() const のような const オーバーロードを持つ関数に対して、
     *  非 const オーバーロードの戻り値を取得するための関数です。
     * 
     *  @tparam SelfPtr 非 const オブジェクトのポインタ型です。
     *  @tparam Invoker const 関数を呼び出すための関数オブジェクト型です。
     * 
     *  @param[in] p_self  非 const オブジェクトのポインタです。
     *  @param[in] invoker const 関数を呼び出すための関数オブジェクトです。
     * 
     *  @return const オーバーロードの戻り値の const を除去した値を返します。
     */
    template<NonConstPointee SelfPtr, std::invocable<AddConstPointee<SelfPtr>> Invoker>
    static constexpr decltype(auto) InvokeAsNonConst(SelfPtr p_self, Invoker&& invoker);
};
//------------------------------------------------------------------------------
} // namespace halloween::util
//------------------------------------------------------------------------------
#include "Halloween/Core/AlgoUtil.hpp"