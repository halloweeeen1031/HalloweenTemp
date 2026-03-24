//------------------------------------------------------------------------------
/*! @file
 *  @brief      ステートマシンコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma

// framework
#include "SDLFramework/Actor.h"
#include "SDLFramework/BehaviourComponent.h"
#include "SDLFramework/DebugMacroDefine.h"
#include "SDLFramework/EComponentId.h"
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
StateMachineComponent<T>::~StateMachineComponent()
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
    const EStateId next_state = getStateId();

    if ( mPrevState.has_value() && (next_state != mPrevState.value()) )
    {
        if ( mStateTable.contains(mPrevState.value()) )
        {
            // 次の新規ステートに入場する前に、直前のステートを退場させる
            mStateTable.at(mPrevState.value())->exit();
        }
    }

    if ( !(mPrevState.has_value()) || (next_state != mPrevState.value()) )
    {
        if ( mStateTable.contains(next_state) )
        {
            // 次の新規ステートに入場する
            mStateTable.at(next_state)->enter();
        }
    }

    mPrevState = next_state;
    mStateTable.at(mPrevState.value())->update();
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
template<class State, typename... Args>
    requires std::is_base_of_v<IState, State>
void StateMachineComponent<T>::createState(T state_id, Args&&... args) noexcept
{
    if ( mStateTable.contains(state_id) )
    {
        FW_LOG_WARNING("{} state already bound.", ToU64(state_id));
        return;
    }

    auto state = std::make_unique<State>(mpActor, std::forward<Args>(args)...);
    mStateTable.emplace(state_id, std::move(p_state));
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
}  //  namespace halloween
//------------------------------------------------------------------------------