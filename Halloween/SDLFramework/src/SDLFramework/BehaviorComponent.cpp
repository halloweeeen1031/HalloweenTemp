//------------------------------------------------------------------------------
/*! @file
 *  @brief      ビヘイビアコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/BehaviorComponent.h"

// framework
#include "SDLFramework/TimeSystem.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
 //------------------------------------------------------------------------------
BehaviorComponent::BehaviorComponent(Actor* p_actor)
    : Super(p_actor)
    , mpActor(p_actor)
{
}
//------------------------------------------------------------------------------
BehaviorComponent::~BehaviorComponent() noexcept
{
}
//------------------------------------------------------------------------------
/*!
 *  更新処理
 */
//------------------------------------------------------------------------------
void BehaviorComponent::update()
{
    const f32     delta_time = TimeSystem::Get()->getDeltaTime();
    const StateId prev_state = mStateId;

    if ( mStateUpdateFuncTable.contains(prev_state) )
    {
        mStateId = mStateUpdateFuncTable.at(prev_state)(mpActor, delta_time);
    }

    FW_LOG_DEBUG("Input action update state. [{} -> {}]", prev_state, mStateId);
}
//------------------------------------------------------------------------------
/*!
 *  バインド
 */
//------------------------------------------------------------------------------
void BehaviorComponent::bindUpdateFunc(StateId state_id, StateId(*func)(Actor*, f32))
{
    if ( mStateUpdateFuncTable.contains(state_id) )
    {
        FW_LOG_WARNING("{} state already bound.", state_id);
        return;
    }

    using namespace std::placeholders;
    mStateUpdateFuncTable.emplace(state_id, std::bind(func, _1, _2));
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------