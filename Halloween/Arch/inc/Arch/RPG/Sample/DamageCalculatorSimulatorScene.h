//------------------------------------------------------------------------------
/*! @file
 *  @brief      ダメージ計算シミュレーターシーン
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Math/Math.h"
#include "Scene/IScene.h"
#include "Scene/ISceneCreator.h"
#include "RPG/ValueObject/AttackPower.h"
#include "RPG/System/DamageCalculator.h"
#include "RPG/ValueObject/DefensePower.h"
#include "RPG/ValueObject/HitPoint.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
/*!
 *  ダメージ計算シミュレーターシーン生成クラス
 */
class DamageCalculatorSimulatorSceneCreator final : public system::ISceneCreator
{
public:
    //! シーン生成
    virtual std::unique_ptr<system::IScene> create() const override;
};
//------------------------------------------------------------------------------
/*!
 *  ダメージ計算シミュレーターシーン
 */
class DamageCalculatorSimulatorScene final : public system::IScene
{
public:
    //! 初期化
    virtual void initialize() override;

    //! 更新処理
    virtual void update(f32) override;

    //! 終了処理
    virtual void finalize() override;

public:
    //! シーンが実行中か
    virtual bool isRunning() const noexcept override
    {
        return mEnemyStatus.isAlive();
    }

private:
    //! 値の型
    using ValueType = s32;

    //! 算術演算
    using Math = math::Math<ValueType>;

    //! 攻撃力
    using Atk = AttackPower<ValueType>;

    //! 防御力
    using Def = DefensePower<ValueType>;

    //! HP
    using HP = HitPoint<ValueType>;

    //! ダメージ計算
    using DmgCalc = DamageCalculator<ValueType>;

private:
    //! プレイヤーのステータス
    struct PlayerStatus
    {
        Atk attack{Math::cOne}; //! 攻撃力
    };

    //! 敵のステータス
    struct EnemyStatus
    {
        Def defense{Math::cOne}; //! 防御力
        HP  hp{Math::cOne};      //! HP

        bool isAlive() const noexcept
        {
            return !(hp.isZero());
        }
    };

private:
    //! 入力待ち
    void waitInput_() const;

private:
    PlayerStatus mPlayerStatus{}; //! プレイヤーのステータス
    EnemyStatus  mEnemyStatus{};  //! 敵のステータス
};
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------