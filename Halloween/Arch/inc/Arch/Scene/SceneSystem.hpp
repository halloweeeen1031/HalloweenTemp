//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーンシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Scene/SceneFactoryRegistry.h"
#include "Scene/SceneSystem.h"

// std
#include <utility>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
template<std::derived_from<ISceneCreator> T, typename... Args>
bool SceneSystem::registerCreator(const SceneID id, Args&&... args) noexcept
{
    if (!mpSceneFactoryRegistry)
    {
        // レジストリがないため
        return false;
    }
    return mpSceneFactoryRegistry->registerCreator<T>(id, std::forward<Args>(args)...);
}
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------