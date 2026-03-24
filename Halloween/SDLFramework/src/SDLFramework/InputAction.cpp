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
namespace {
//------------------------------------------------------------------------------
//! 入力が Hold とみなされるまでの更新回数の閾値
constexpr u64 cHoldThreshold = 60;
//------------------------------------------------------------------------------
}  //  namespace 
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
    mState            = EState::None;
    mStateUpdateCount = 0;
}
//------------------------------------------------------------------------------
void InputAction::update(bool is_pressed) noexcept
{
    // 更新回数をインクリメント
    mStateUpdateCount = std::min(mStateUpdateCount, UINT64_MAX - 1) + 1;

    const EState prev_state = mState;

    if ( mStateUpdateFuncTable.contains(prev_state))
    {
        mState = mStateUpdateFuncTable.at(prev_state)(is_pressed);
    }

    // ステートの Enter 処理
    if ( mState != prev_state )
    {
        mStateUpdateCount = 0;
    }

    FW_LOG_DEBUG("Input action update state. [{} -> {}]",
                 ToU32(prev_state), ToU32(mState));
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
    if ( !is_pressed )
    {
        return EState::Released;
    }

    if ( mStateUpdateCount >= cHoldThreshold )
    {
        return EState::Hold;
    }
    return EState::Pressed;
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