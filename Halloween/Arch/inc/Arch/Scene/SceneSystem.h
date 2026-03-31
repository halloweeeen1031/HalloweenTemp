//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーンシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Scene/ISceneCreator.h"
#include "Scene/SceneID.h"

// std
#include <concepts>
#include <memory>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class IScene;
class SceneFactory;
class SceneFactoryRegistry;
//------------------------------------------------------------------------------
class SceneSystem final
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit SceneSystem();

    /*!
     *  @brief デストラクタです。
     */
    ~SceneSystem() noexcept;

public:
    /*!
     *  @brief     更新処理です。
     *  @param[in] delta_time デルタタイム
     */
    void update(float delta_time);

public:
    /*!
     *  @brief     シーン生成クラスを登録します。
     *  @param[in] id   生成するシーンの ID
     *  @param[in] args 登録するシーン生成クラスのコンストラクタに渡す引数
     *  @return    登録に成功した場合は true を返します。
     */
    template<std::derived_from<ISceneCreator> T, typename... Args>
    bool registerCreator(const SceneID id, Args&&... args) noexcept;

    /*!
     *  @brief     シーンの切り替えを行います。
     *  @param[in] scene_id 切り替え先のシーン ID
     */
    void changeScene(const SceneID scene_id);

private:
    std::unique_ptr<SceneFactory>         mpSceneFactory{nullptr};         //! シーンファクトリー
    std::unique_ptr<SceneFactoryRegistry> mpSceneFactoryRegistry{nullptr}; //! シーンファクトリー登録

    std::unique_ptr<IScene> mpCurrentScene{nullptr}; //! 現在のシーン
};
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------
#include "Scene/SceneSystem.hpp"
//------------------------------------------------------------------------------