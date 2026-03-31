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
#include <Scene/SceneSystem.h>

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

class TitleSceneCreator final : public halloween::system::ISceneCreator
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
    halloween::system::SceneSystem scene_system{};
    {
        scene_system.registerCreator<TitleSceneCreator>(SCENE_ID_TITLE);

        scene_system.changeScene(SCENE_ID_TITLE);

        scene_system.update(0.0f);
    }

    return 0;
}
//------------------------------------------------------------------------------