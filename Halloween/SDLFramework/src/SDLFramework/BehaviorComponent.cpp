//------------------------------------------------------------------------------
/*! @file
 *  @brief      ビヘイビアコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/BehaviorComponent.h"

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
    const StateId prev_state = mStateId;

    if ( mStateUpdateFuncTable.contains(prev_state) )
    {
        mStateId = mStateUpdateFuncTable.at(prev_state)(mpActor);
    }

    FW_LOG_DEBUG("Input action update state. [{} -> {}]", prev_state, mStateId);
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------