//------------------------------------------------------------------------------
/*! @file
 *  @brief      ダメージ計算シミュレーターシーン
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "RPG/Sample/DamageCalculatorSimulatorScene.h"

// arch
#include "RPG/Core/RPGIOStream.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
std::unique_ptr<system::IScene> DamageCalculatorSimulatorSceneCreator::create() const
{
    auto scene = std::make_unique<DamageCalculatorSimulatorScene>();
    return scene;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void DamageCalculatorSimulatorScene::initialize()
{
    // ステータス入力

    std::cout << "プレイヤーの攻撃力を入力してください：";
    std::cin >> mPlayerStatus.attack;

    std::cout << "敵の防御力を入力してください：";
    std::cin >> mEnemyStatus.defense;

    std::cout << "敵の HP を入力してください：";
    std::cin >> mEnemyStatus.hp;

    std::cout << std::endl;
}
//------------------------------------------------------------------------------
void DamageCalculatorSimulatorScene::update(f32)
{
    // ダメージ計算
    const auto damage = DmgCalc::calc(mPlayerStatus.attack, mEnemyStatus.defense);

    // 結果表示
    std::cout << "与えたダメージ：" << damage << std::endl;

    mEnemyStatus.hp -= damage;

    std::cout << "敵の残り HP：" << mEnemyStatus.hp << std::endl;

    waitInput_();
}
//------------------------------------------------------------------------------
void DamageCalculatorSimulatorScene::finalize()
{
    std::cout << "敵を倒した！" << std::endl;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void DamageCalculatorSimulatorScene::waitInput_() const
{
    std::cin.clear();

    if ( std::cin.rdbuf()->in_avail() > 0 )
    {
        // 不要な入力を破棄する
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cin.get();
}
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------