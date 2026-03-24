//------------------------------------------------------------------------------
/*! @file
 *  @brief      ビヘイビアコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/BehaviourComponent.h"
#include "SDLFramework/DebugMacroDefine.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
template<class T>
void BehaviourComponent::bindUpdateFunc(StateId state_id, T* p_self, StateId(T::* func)(Actor*, f32))
{
    if ( mStateUpdateFuncTable.contains(state_id) )
    {
        FW_LOG_WARNING("{} state already bound.", state_id);
        return;
    }

    using namespace std::placeholders;
    mStateUpdateFuncTable.emplace(state_id, std::bind(func, p_self, _1, _2));
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------