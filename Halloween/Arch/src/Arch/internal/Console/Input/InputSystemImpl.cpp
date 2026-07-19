//------------------------------------------------------------------------------
/*! @file
 *  @brief      コンソール入力システム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "InputSystemImpl.h"

// std
#include <algorithm>
//------------------------------------------------------------------------------
#if HW_FEATURE_CONSOLE
//------------------------------------------------------------------------------
// arch
#include "ScancodeSet.h"
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!
 *  初期化/更新/終了
 */
//------------------------------------------------------------------------------
bool InputSystem::Impl::initialize()
{
    std::ranges::for_each(mActionTable, [](auto& action) { action.reset(); });

    return true;
}
//------------------------------------------------------------------------------
void InputSystem::Impl::update()
{
    const Scancode scancode{_getch()}; // キー入力した値

    for ( EKeyCode key_code = EKeyCode::Start; key_code < EKeyCode::End; ++key_code)
    {
        // 対応するスキャンコードのいずれかが押されているかチェック
        const bool is_pressed = cScancodeTable[ToSizeT(key_code)].contains(scancode);

        // キーコードに対応するアクションを更新する
        getAction_(key_code)->update(is_pressed);
    }
}
//------------------------------------------------------------------------------
void InputSystem::Impl::finalize()
{
    std::ranges::for_each(mActionTable, [](auto& action) { action.reset(); });
}
//------------------------------------------------------------------------------
/*!
 *  入力判定
 */
//------------------------------------------------------------------------------
bool InputSystem::Impl::isPressed(const EKeyCode key_code) const noexcept
{
    return getAction_(key_code)->isPressed();
}
//------------------------------------------------------------------------------
bool InputSystem::Impl::isHold(const EKeyCode key_code) const noexcept
{
    return getAction_(key_code)->isHold();
}
//------------------------------------------------------------------------------
bool InputSystem::Impl::isReleased(const EKeyCode key_code) const noexcept
{
    return getAction_(key_code)->isReleased();
}
//------------------------------------------------------------------------------
/*!
 *  入力アクションのゲッター
 */
//------------------------------------------------------------------------------
InputAction* InputSystem::Impl::getAction_(const EKeyCode key_code) noexcept
{
    return &(mActionTable[ToSizeT(key_code)]);
}
//------------------------------------------------------------------------------
const InputAction* InputSystem::Impl::getAction_(const EKeyCode key_code) const noexcept
{
    return &(mActionTable[ToSizeT(key_code)]);
}
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------
#endif // HW_FEATURE_CONSOLE
//------------------------------------------------------------------------------