//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// arch
#include <Scene/IScene.h>
#include <Scene/SceneID.h>
#include <Scene/SceneCreator.h>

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
    }
};

//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    auto* p_scene_creator = new halloween::system::SceneCreator(1);
    return 0;
}
//------------------------------------------------------------------------------
