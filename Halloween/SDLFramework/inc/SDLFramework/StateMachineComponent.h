//------------------------------------------------------------------------------
/*! @file
 *  @brief      ステートマシンコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Concept.h"
#include "SDLFramework/DebugMacroDefine.h"
#include "SDLFramework/IComponent.h"

// std
#include <memory>
#include <optional>
#include <unordered_map>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Actor;
class BehaviourComponent;
//------------------------------------------------------------------------------
/*!
 *  @brief ステート
 */
class IState
{
public:
    /*!
     *  @brief デストラクタです。
     */
    virtual ~IState() noexcept = default;

public:
    /*!
     *  @brief ステートの入場処理です。
     */
    virtual void enter() = 0;

    /*!
     *  @brief ステートの更新処理です。
     */
    virtual void update() = 0;

    /*!
     *  @brief ステートの退場処理です。
     */
    virtual void exit() = 0;

protected:
    /*!
     *  @brief コンストラクタ
     */
    explicit IState(Actor* p_actor)
    {
        FW_LOG_ERROR_UNLESS(p_actor, "Actor is nullptr.");
    };
};
//------------------------------------------------------------------------------
template<Enum T>
class StateMachineComponent final : public IComponent
{
    //! エイリアス
    using Super = IComponent;
    using Self  = StateMachineComponent;

public:
    /*!
     *  @brief      コンストラクタです。
     *  @param[out] p_actor コンポーネントを持つアクター
     */
    StateMachineComponent(Actor* p_actor);

    /*!
     *  @brief デストラクタです。
     */
    virtual ~StateMachineComponent() noexcept;

public:
    /*!
     *  @brief 更新処理です。
     */
    virtual void update() override final;

public:
    /*!
     *  @brief  ステート ID を取得します。
     *  @return 現在のステート ID を返します。
     */
    T getStateId() const noexcept;

public:
    /*!
     *  @brief  ステートを生成します。
     *  @tparam State 生成するステートクラス
     *  @tparam Args  ステートクラスのコンストラクタの引数
     */
    template<class State, typename... Args>
        requires std::is_base_of_v<IState, State>
    void createState(T state_id, Args&&... args) noexcept;

private:
    /*!
     *  @brief ステート ID
     */
    using EStateId = T;

    /*!
     *  @brief ステートクラスのポインタ
     */
    using StatePtr = std::unique_ptr<IState>;

    /*!
     *  @brief ステートテーブル
     */
    using StateTable = std::unordered_map<EStateId, StatePtr>;

private:
    /*!
     *  @brief  ビヘイビアを取得します。
     *  @return アクターが持つビヘイビアコンポーネントを返します。
     */
    BehaviourComponent* getBehaviour_() const noexcept;

private:
    Actor* mpActor = nullptr; //! アクター

    StateTable              mStateTable{};             //! ステートテーブル
    std::optional<EStateId> mPrevState = std::nullopt; //! 前回のステート
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#include "SDLFramework/StateMachineComponent.hpp"
//------------------------------------------------------------------------------