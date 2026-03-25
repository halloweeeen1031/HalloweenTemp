//------------------------------------------------------------------------------
/*! @file
 *  @brief      ステートマシンコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Actor.h"
#include "SDLFramework/BehaviourComponent.h"
#include "SDLFramework/DebugMacroDefine.h"
#include "SDLFramework/EComponentId.h"
#include "SDLFramework/IState.h"
#include "SDLFramework/StateMachineComponent.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
template<Enum T>
StateMachineComponent<T>::StateMachineComponent(Actor* p_actor)
    : IComponent(p_actor)
    , mpActor(p_actor)
{
}
//------------------------------------------------------------------------------
template<Enum T>
StateMachineComponent<T>::~StateMachineComponent() noexcept
{
    if ( mPrevState.has_value() )
    {
        if ( mStateTable.contains(mPrevState.value()) )
        {
            mStateTable.at(mPrevState.value())->exit();
        }
    }
}
//------------------------------------------------------------------------------
/*!
 *  更新
 */
//------------------------------------------------------------------------------
template<Enum T>
void StateMachineComponent<T>::update()
{
    const EStateId current_state = getStateId();

    if ( !hasStateChanged_(current_state) )
    {
        return;
    }

    // 次のステートに入場する前に、直前のステートを退場させる
    if ( mPrevState.has_value() )
    {
        exit(mPrevState.value());
    }

    enter(current_state);
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
template<Enum T>
T StateMachineComponent<T>::getStateId() const noexcept
{
    const auto current_state = static_cast<EStateId>(getBehaviour_()->getStateId());
    return current_state;
}
//------------------------------------------------------------------------------
/*!
 *  生成
 */
 //------------------------------------------------------------------------------
template<Enum T>
template<std::derived_from<IState> State, typename... Args>
void StateMachineComponent<T>::createState(T state_id, Args&&... args) noexcept
{
    if ( mStateTable.contains(state_id) )
    {
        FW_LOG_WARNING("{} state already bound.", ToU64(state_id));
        return;
    }

    auto state = std::make_unique<State>(std::forward<Args>(args)...);
    {
        const auto id = static_cast<BehaviourComponent::StateId>(state_id);
        getBehaviour_()->bindUpdateFunc(id, state.get(), &State::update);
    }
    mStateTable.emplace(state_id, std::move(state));
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
template<Enum T>
BehaviourComponent* StateMachineComponent<T>::getBehaviour_() const noexcept
{
    auto* p_behaviour = mpActor->getComponent<BehaviourComponent>(EComponentId::Behaviour);
    FW_LOG_ERROR_UNLESS(p_behaviour, "Behaviour is nullptr.");

    return p_behaviour;
}
//------------------------------------------------------------------------------
template<Enum T>
bool StateMachineComponent<T>::hasStateChanged_(EStateId state_id) const noexcept
{
    if ( !(mPrevState.has_value()) )
    {
        // 引数のステート ID が新規ステートになるため
        return true;
    }

    const bool has_changed = (state_id != mPrevState.value());
    return has_changed;
}
//------------------------------------------------------------------------------
/*!
 *  入場 / 退場
 */
//------------------------------------------------------------------------------
template<Enum T>
void StateMachineComponent<T>::enter(EStateId state_id) noexcept
{
    // NOTE() 入場してから設定したほうがよい？
    mPrevState = state_id;

    if (const bool has_state = mStateTable.contains(state_id); !has_state)
    {
        // 入場させるステートがない
        return;
    }

    mStateTable.at(state_id)->enter();
}
//------------------------------------------------------------------------------
template<Enum T>
void StateMachineComponent<T>::exit(EStateId state_id) noexcept
{
    // NOTE() 退場してからリセットしたほうがよい？
    mPrevState.reset();

    if (const bool has_state = mStateTable.contains(state_id); !has_state)
    {
        // 退場させるステートがない
        return;
    }

    mStateTable.at(state_id)->exit();
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------