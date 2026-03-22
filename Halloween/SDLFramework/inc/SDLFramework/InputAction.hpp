//------------------------------------------------------------------------------
/*! @file
 *  @brief      入力アクション
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/InputAction.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
template<class T>
InputAction::StateUpdateFunc InputAction::bindUpdateFunc_(T* p_self, EState(T::* func)(bool) noexcept) const noexcept
{
    auto update_func = [p_self, func] (bool is_pressed) {
        FW_LOG_ERROR_UNLESS(p_self, "Action is nullptr.");
        return (p_self->*func)(is_pressed);
    };
    return update_func;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------