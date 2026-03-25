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
class IState;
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
    explicit StateMachineComponent(Actor* p_actor);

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
    template<std::derived_from<IState> State, typename... Args>
    void createState(T state_id, Args&&... args) noexcept;

private:
    /*!
     *  @brief ステート ID です。
     */
    using EStateId = T;

    /*!
     *  @brief ステートテーブルです。
     */
    using StateTable = std::unordered_map<EStateId, std::unique_ptr<IState>>;

private:
    /*!
     *  @brief  ビヘイビアを取得します。
     *  @return アクターが持つビヘイビアコンポーネントを返します。
     */
    BehaviourComponent* getBehaviour_() const noexcept;

    /*!
     *  @brief     ステートが変更したか取得します。
     *  @param[in] 変更後のステート ID
     *  @return    直前のステートから変更した場合は true を返します。
     */
    bool hasStateChanged_(EStateId state_id) const noexcept;

private:
    /*!
     *  @brief     指定ステートを入場させます。
     *  @param[in] state_id 入場させるステート ID
     */
    void enter(EStateId state_id) noexcept;

    /*!
     *  @brief     指定ステートを退場させます。
     *  @param[in] state_id 退場させるステート ID
     */
    void exit(EStateId state_id) noexcept;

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