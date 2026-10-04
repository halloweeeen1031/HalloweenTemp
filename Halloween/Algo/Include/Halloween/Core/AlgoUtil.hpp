//------------------------------------------------------------------------------
//! @file
//! @brief     Algo ユーティリティです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Core/AlgoUtil.h"

// std
#include <functional>
#include <utility>
//------------------------------------------------------------------------------
namespace halloween::util {
//------------------------------------------------------------------------------
template<NonConstPointee SelfPtr, std::invocable<AddConstPointee<SelfPtr>> Invoker>
constexpr decltype(auto) AlgoUtil::InvokeAsNonConst(SelfPtr p_self, Invoker&& invoker)
{
    using ConstSelfPointee = AddConstPointee<SelfPtr>;                        // const overload を呼び出すための型
    using ConstResult      = std::invoke_result_t<Invoker, ConstSelfPointee>; // const overload の戻り値の型

    const auto ptr = static_cast<ConstSelfPointee>(p_self);
    if constexpr (std::is_pointer_v<ConstResult>)
    {
        using NonConstResult = RemoveConstPointee<ConstResult>;
        return const_cast<NonConstResult>(std::invoke(std::forward<Invoker>(invoker), ptr));
    }
    else if constexpr (std::is_reference_v<ConstResult>)
    {
        using NonConstResult = RemoveConstReferent<ConstResult>;
        return const_cast<NonConstResult>(std::invoke(std::forward<Invoker>(invoker), ptr));
    }
    else
    {
        return std::invoke(std::forward<Invoker>(invoker), ptr);
    }
}
//------------------------------------------------------------------------------
} // namespace halloween::util
//------------------------------------------------------------------------------