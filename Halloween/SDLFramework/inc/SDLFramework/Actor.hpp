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
template<std::derived_from<IComponent> Component>
Component* Actor::getComponent(EComponentId comp_id) const noexcept
{
    IComponent* p_comp = getComponent(comp_id);
    return dynamic_cast<Component*>(p_comp); // static_cast<>
}
//------------------------------------------------------------------------------
/*!
 *  追加 / 削除
 */
//------------------------------------------------------------------------------
template<std::derived_from<IComponent> Component, typename... Args>
bool Actor::addComponent(EComponentId comp_id, Args&&... args) noexcept
{
    auto comp = std::make_unique<Component>(this, std::forward<Args>(args)...);
    if (!comp)
    {
        FW_LOG_ERROR("Failed to add component. [{}]", ToU64(comp_id));
        return false;
    }

    auto [_, result] = mCompTable.try_emplace(comp_id, std::move(comp));
    return result;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------