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
#include <functional>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!
 *  更新
 */
//------------------------------------------------------------------------------
void InputAction::reset() noexcept
{
    // 初期ステートに入場する
    changeState_(EState::None);
}
//------------------------------------------------------------------------------
void InputAction::update(const bool is_pressed) noexcept
{
    incrementUpdateCount_();
    
    const EState next_state = std::invoke(cStateUpdateFuncTable[ToSizeT(mState)], this, is_pressed);
    if (next_state == mState)
    {
        // ステート遷移が発生していない
        return;
    }

    // 新しいステートに入場する
    changeState_(next_state);
}
//------------------------------------------------------------------------------
/*!
 *  各ステートの更新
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

    //! 入力が Hold とみなされるまでの更新回数の閾値
    constexpr u32 cHoldThreshold = 60;

    const bool is_hold = (mUpdateCount >= cHoldThreshold); // 長押ししているか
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
/*!
 *  ステート共通の処理
 */
//------------------------------------------------------------------------------
void InputAction::incrementUpdateCount_() noexcept
{
    using Math = math::Math<decltype(mUpdateCount)>;
    if (mUpdateCount >= Math::cMax)
    {
        // オーバーフロー対策
        return;
    }

    ++mUpdateCount;
}
//------------------------------------------------------------------------------
void InputAction::changeState_(const EState state) noexcept
{
    mState       = state;
    mUpdateCount = 0;
}
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------