//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーンシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Scene/SceneId.h"

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class IScene;
//------------------------------------------------------------------------------
class SceneSystem final
{
public:
    /*!
     *  @brief     更新処理です。
     *  @param[in] delta_time デルタタイム
     */
    void update(float delta_time);

public:
    /*!
     *  @brief     シーンの切り替えを行います。
     *  @param[in] scene_id 切り替え先のシーン ID
     */
    void changeScene(const SceneId& scene_id);

private:
    std::unique_ptr<IScene> mpCurrentScene = nullptr; //! 現在のシーン
};
//------------------------------------------------------------------------------
}  //  namespace halloween::system
//------------------------------------------------------------------------------