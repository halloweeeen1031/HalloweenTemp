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
#include <Scene/SceneFactory.h>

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
    halloween::system::SceneFactory scene_factory{};
    return 0;
}
//------------------------------------------------------------------------------
