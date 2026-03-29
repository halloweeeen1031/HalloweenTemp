//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーン生成クラスのレジストリ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Scene/SceneFactoryRegistry.h"

// std
#include <utility>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class IScene;
class SceneSystem;
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<std::derived_from<SceneFactoryRegistry::Creator> T, typename... Args>
bool SceneFactoryRegistry::registerCreator(const SceneID id, Args&&... args) noexcept
{
    return registerCreator_(id, std::make_unique<T>(std::forward<Args>(args)...));
}
//------------------------------------------------------------------------------
}  //  namespace halloween::system
//------------------------------------------------------------------------------