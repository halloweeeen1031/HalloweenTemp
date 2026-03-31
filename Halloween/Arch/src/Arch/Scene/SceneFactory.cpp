//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーン生成クラス
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "Scene/SceneFactory.h"

// arch
#include "GoF/ICreator.h"
#include "Scene/SceneFactoryRegistry.h"

// std
#include <cassert>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
SceneFactory::SceneFactory(const SceneFactoryRegistry* p_registry)
    : mpRegistry(p_registry)
{
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
SceneFactory::Product SceneFactory::create(const SceneID id) const
{
    assert(mpRegistry && "Scene Factory Registry is nullptr.");

    if ( const auto* p_creator = mpRegistry->find(id) )
    {
        return p_creator->create();
    }

    // シーン生成クラスがないため
    return nullptr;
}
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------