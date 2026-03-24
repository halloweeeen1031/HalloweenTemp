//------------------------------------------------------------------------------
/*! @file
 *  @brief      アクター
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Actor.h"
#include "SDLFramework/DebugMacroDefine.h"
#include "SDLFramework/IComponent.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
template<class Component>
    requires std::is_base_of_v<IComponent, Component>
Component* Actor::getComponent(EComponentId comp_id) const noexcept
{
    IComponent* p_comp = getComponent(comp_id);
    return static_cast<Component*>(p_comp);  // or dynamic_cast<>
}
//------------------------------------------------------------------------------
/*!
 *  追加 / 削除
 */
//------------------------------------------------------------------------------
template<class Component, typename... Args>
    requires std::is_base_of_v<IComponent, Component>
bool Actor::addComponent(EComponentId comp_id, Args&&... args) noexcept
{
    auto p_comp = std::make_unique<Component>(this, std::forward<Args>(args)...);
    if (!p_comp)
    {
        FW_LOG_ERROR("Failed to add component. [{}]", ToU64(comp_id));
        return false;
    }

    auto [_, result] = mCompTable.try_emplace(comp_id, std::move(p_comp));
    return result;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------