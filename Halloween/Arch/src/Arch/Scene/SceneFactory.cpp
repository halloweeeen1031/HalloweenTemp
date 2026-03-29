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
SceneFactory::Product SceneFactory::create(const SceneID id) const
{
    assert(mpRegistry);

    if ( const auto* p_creator = mpRegistry->get(id) )
    {
        return p_creator->create();
    }

    // シーン生成クラスがないため
    return nullptr;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
SceneFactory::SceneFactory(const SceneFactoryRegistry* p_registry)
    : mpRegistry(p_registry)
{
}
//------------------------------------------------------------------------------
}  //  namespace halloween::system
//------------------------------------------------------------------------------