//------------------------------------------------------------------------------
/*! @file
 *  @brief      入力アクション
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/InputAction.h"

//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
InputAction::InputAction()
    : mStateUpdateFuncTable({
        { EState::None,     bindUpdateFunc_(this, &InputAction::stateNoneUpdate_)},
        { EState::Pressed,  bindUpdateFunc_(this, &InputAction::statePressedUpdate_)},
        { EState::Hold,     bindUpdateFunc_(this, &InputAction::stateHoldUpdate_)},
        { EState::Released, bindUpdateFunc_(this, &InputAction::stateReleasedUpdate_)}
    })
{
}
//------------------------------------------------------------------------------
/*!
 *  更新
 */
//------------------------------------------------------------------------------
void InputAction::reset() noexcept
{
    mState = EState::None;
}
//------------------------------------------------------------------------------
void InputAction::update(bool is_pressed) noexcept
{
    if ( const EState current_state = mState; 
        mStateUpdateFuncTable.contains(current_state))
    {
        mState = mStateUpdateFuncTable.at(mState)(is_pressed);

        FW_LOG_DEBUG("input action update state. [{} -> {}]", 
                     ToU32(current_state), ToU32(mState));
    }
}
//------------------------------------------------------------------------------
/*!
 *  ステート更新
 */
//------------------------------------------------------------------------------
InputAction::EState InputAction::stateNoneUpdate_(bool is_pressed) noexcept
{
    if ( is_pressed )
    {
        return EState::Pressed;
    }
    return EState::None;
}
//------------------------------------------------------------------------------
InputAction::EState InputAction::statePressedUpdate_(bool is_pressed) noexcept
{
    if ( is_pressed )
    {
        return EState::Hold;
    }
    return EState::Released;
}
//------------------------------------------------------------------------------
InputAction::EState InputAction::stateHoldUpdate_(bool is_pressed) noexcept
{
    if ( is_pressed )
    {
        return EState::Hold;
    }
    return EState::Released;
}
//------------------------------------------------------------------------------
InputAction::EState InputAction::stateReleasedUpdate_(bool is_pressed) noexcept
{
    if ( is_pressed )
    {
        return EState::Pressed;
    }
    return EState::None;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------