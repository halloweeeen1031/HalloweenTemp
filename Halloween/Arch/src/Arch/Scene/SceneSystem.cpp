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
#include "Scene/SceneFactory.h"
#include "Scene/SceneFactoryRegistry.h"
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
SceneSystem::SceneSystem()
{
    mpSceneFactoryRegistry = std::make_unique<SceneFactoryRegistry>();
    mpSceneFactory         = std::make_unique<SceneFactory>(mpSceneFactoryRegistry.get());
}
//------------------------------------------------------------------------------
SceneSystem::~SceneSystem() noexcept
{
}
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
    auto next_scene = mpSceneFactory->create(scene_id);
    if ( !next_scene )
    {
        // 遷移先のシーンがないため
        return;
    }

    // 現在のシーンを終了
    if( mpCurrentScene )
    {
        mpCurrentScene->finalize();
    }

    // 次のシーンを初期化
    next_scene->initialize();

    // NOTE() 現状はシーンの切り替えを即座に行う
    mpCurrentScene = std::move(next_scene);
}
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------