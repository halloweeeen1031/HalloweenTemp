//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーンシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "Scene/SceneSystem.h"

// arch
#include "Scene/IScene.h"
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void SceneSystem::update(float delta_time)
{
    if ( mpCurrentScene )
    {
        mpCurrentScene->update(delta_time);
    }
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void SceneSystem::changeScene(const SceneID scene_id)
{
#if 0

    // HACK() 生成責任を持つ
    if ( scene_id == "Title" )
    {
        mpCurrentScene = std::make_unique<TitleScene>();
    }
    else if ( scene_id == "Game" )
    {
        mpCurrentScene = std::make_unique<GameScene>();
    }

#endif // 0
}
//------------------------------------------------------------------------------
}  //  namespace halloween::system
//------------------------------------------------------------------------------