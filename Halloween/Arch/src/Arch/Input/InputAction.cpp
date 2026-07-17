//------------------------------------------------------------------------------
/*! @file
 *  @brief      入力アクション
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "Input/InputAction.h"

// arch
#include "Math/Math.h"

// std
#include <cassert>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
namespace {
//------------------------------------------------------------------------------
//! 入力が Hold とみなされるまでの更新回数の閾値
constexpr u32 cHoldThreshold = 60;
//------------------------------------------------------------------------------
}  //  namespace 
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ
 */
//------------------------------------------------------------------------------
InputAction::InputAction()
    : mStateUpdateFuncTable{
          [this](bool is_pressed) { return updateInNone_(is_pressed); },
          [this](bool is_pressed) { return updateInPressed_(is_pressed); },
          [this](bool is_pressed) { return updateInHold_(is_pressed); },
          [this](bool is_pressed) { return updateInReleased_(is_pressed); }
    }
{
}
//------------------------------------------------------------------------------
/*!
 *  更新
 */
//------------------------------------------------------------------------------
void InputAction::reset() noexcept
{
    mState       = EState::None;
    mUpdateCount = 0;
}
//------------------------------------------------------------------------------
void InputAction::update(const bool is_pressed) noexcept
{
    // オーバーフロー対策
    if ( mUpdateCount < math::Math<u32>::cMax )
    {
        ++mUpdateCount;
    }
    
    const EState next_state = mStateUpdateFuncTable[ToSizeT(mState)](is_pressed);
    if (next_state == mState)
    {
        // ステート遷移が発生していない
        return;
    }

    // 新しいステートの更新を開始するため
    mUpdateCount = 0;
    mState       = next_state;
}
//------------------------------------------------------------------------------
/*!
 *  ステート更新
 */
//------------------------------------------------------------------------------
InputAction::EState InputAction::updateInNone_(const bool is_pressed) const noexcept
{
    return is_pressed ? EState::Pressed : EState::None;
}
//------------------------------------------------------------------------------
InputAction::EState InputAction::updateInPressed_(const bool is_pressed) const noexcept
{
    if ( !is_pressed )
    {
        return EState::Released;
    }

    const bool is_hold = mUpdateCount >= cHoldThreshold; // 長押ししているか
    return is_hold ? EState::Hold : EState::Pressed;
}
//------------------------------------------------------------------------------
InputAction::EState InputAction::updateInHold_(const bool is_pressed) const noexcept
{
    return is_pressed ? EState::Hold : EState::Released;
}
//------------------------------------------------------------------------------
InputAction::EState InputAction::updateInReleased_(const bool is_pressed) const noexcept
{
    return is_pressed ? EState::Pressed : EState::None;
}
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------