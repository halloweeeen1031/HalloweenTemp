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
Component* Actor::getComponent(ComponentID comp_id) const noexcept
{
    IComponent* p_com = getComponent(comp_id);
    return static_cast<Component*>(p_comp);  // or dynamic_cast<>
}
//------------------------------------------------------------------------------
/*!
 *  追加 / 削除
 */
//------------------------------------------------------------------------------
template<class Component, typename... Args>
    requires std::is_base_of_v<IComponent, Component>
bool Actor::addComponent(ComponentID comp_id, Args&&... args) noexcept
{
    auto p_comp = std::make_unique<Component>(std::forward<Args>(args)...);
    if (!p_comp)
    {
        FW_LOG_ERROR("Failed to add component. [{}]", comp_id);
        return false;
    }

    auto [_, result] = mCompTable.try_emplace(comp_id, p_comp);
    return result;
}
//------------------------------------------------------------------------------
bool Actor::removeComponent(ComponentID comp_id) noexcept
{
    const bool result = mCompTable.erase(comp_id) > 0;
    return result;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------