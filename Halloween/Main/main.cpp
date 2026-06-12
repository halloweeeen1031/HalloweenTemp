//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// arch
#include "Scene/SceneSystem.h"
#include "RPG/Sample/DamageCalculatorSimulatorScene.h"
//------------------------------------------------------------------------------
int main(int argc, char* arg)
{
    halloween::system::SceneSystem scene_sys{};
    {
        scene_sys.registerCreator<halloween::rpg::DamageCalculatorSimulatorSceneCreator>(0);
    }

    scene_sys.changeScene(0);
    
    scene_sys.update(1.f / 60.f);

    scene_sys.changeScene(-1);

    return 0;
}
//------------------------------------------------------------------------------