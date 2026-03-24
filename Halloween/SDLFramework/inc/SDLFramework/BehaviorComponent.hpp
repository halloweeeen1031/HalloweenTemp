//------------------------------------------------------------------------------
/*! @file
 *  @brief      ビヘイビアコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/BehaviorComponent.h"
#include "SDLFramework/DebugMacroDefine.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
template<class T>
void BehaviorComponent::bindUpdateFunc(StateId state_id, T* p_self, StateId(T::* func)(Actor*))
{
    if ( mStateUpdateFuncTable.contains(state_id) )
    {
        FW_LOG_WARNING_UNLESS(!hasActor_(p_actor), "{} state already bound.");
        return;
    }

    using namespace std::placeholders;
    if (!p_self)
    {
        mStateUpdateFuncTable.emplace(state_id, std::bind(func, p_self, _1, _2));
        return;
    }

    mStateUpdateFuncTable.emplace(state_id, std::bind(func, _1, _2));
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------