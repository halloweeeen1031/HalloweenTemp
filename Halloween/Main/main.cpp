//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// arch
#include <GoF/ICreator.h>
#include <Scene/IScene.h>
#include <Scene/SceneID.h>
#include <Scene/SceneFactory.h>
#include <Scene/SceneFactoryRegistry.h>

//! アプリ層のシーン ID
enum AppSceneID : halloween::system::SceneID
{
    SCENE_ID_TITLE = 0 //! タイトルシーン
};

class TitleScene final : public halloween::system::IScene
{
public:
    virtual void update(float delta_time) override
    {
        std::cout << "Title Scene update." << std::endl;

        std::cin.get();
    }
};

class TitleSceneCreator final : public halloween::creational::ICreator<std::unique_ptr<halloween::system::IScene>>
{
public:
    virtual Product create() const override
    {
        return std::make_unique<TitleScene>();
    }
};

//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    halloween::system::SceneFactoryRegistry scene_factory_registry{};
    {
        scene_factory_registry.registerCreator<TitleSceneCreator>(SCENE_ID_TITLE);
    }

    halloween::system::SceneFactory scene_factory{&scene_factory_registry};
    {
        auto title_scene = scene_factory.create(SCENE_ID_TITLE);
        title_scene->update(0.0f);
    }

    return 0;
}
//------------------------------------------------------------------------------
