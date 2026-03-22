//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL 入力システム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "InputSystemImpl.h"

// framework
#include "SDLFramework/Alias.h"
#include "SDLFramework/Concept.h"

//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
#include <SDL3/SDL_keyboard.h>
//------------------------------------------------------------------------------
#endif // FW_FEATURE_SDL
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
namespace {
//------------------------------------------------------------------------------
template<Enum T>
T operator++(T value) noexcept
{
    return static_cast<T>(ToU32(value) + 1);
}
//------------------------------------------------------------------------------
}  //  namespace 
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
InputSystem::Impl::Impl()
{
    for ( EKeyCode key_code = EKeyCode::Start; key_code < EKeyCode::End; ++key_code)
    {
        mActionTable.emplace(key_code, InputAction());
    }
}
//------------------------------------------------------------------------------
/*!
 *  初期化 / 更新 / 終了
 */
//------------------------------------------------------------------------------
bool InputSystem::Impl::initialize()
{
    for ( auto& [key, action] : mActionTable )
    {
        action.reset();
    }

    return true;
}
//------------------------------------------------------------------------------
void InputSystem::Impl::update()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState
    const auto key_states = SDL_GetKeyboardState(NULL);

    for ( SDL_Scancode scancode = SDL_SCANCODE_UNKNOWN; scancode < SDL_SCANCODE_COUNT; ++scancode )
    {
        // スキャンコードをキーコードに変換する
        EKeyCode key_code = EKeyCode::End;
        if ( !convert(scancode, &key_code) )
        {
            continue;
        }

        // キーコードに対応するアクションを更新する
        auto& action = mActionTable.at(key_code);
        action.update(key_states[scancode]);
    }
}
//------------------------------------------------------------------------------
void InputSystem::Impl::finalize()
{
    // 全てのキーをリセットする
    for ( auto& [key, action] : mActionTable )
    {
        action.reset();
    }
}
//------------------------------------------------------------------------------
/*!
 *  アクション
 */
//------------------------------------------------------------------------------
bool InputSystem::Impl::isPressed(EKeyCode key_code) const noexcept
{
    const bool is_pressed = mActionTable.at(key_code).isPressed();
    return is_pressed;
}
//------------------------------------------------------------------------------
bool InputSystem::Impl::isHold(EKeyCode key_code) const noexcept
{
    const bool is_pressed = mActionTable.at(key_code).isHold();
    return is_pressed;
}
//------------------------------------------------------------------------------
bool InputSystem::Impl::isReleased(EKeyCode key_code) const noexcept
{
    const bool is_pressed = mActionTable.at(key_code).isReleased();
    return is_pressed;
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
bool InputSystem::Impl::convert(SDL_Scancode src, EKeyCode* dst) const noexcept
{
    if ( !dst )
    {
        FW_LOG_ERROR("dst is nullptr.");
        return false;
    }

    *dst = EKeyCode::End;

    switch ( src )
    {
    case SDL_SCANCODE_ESCAPE:
    {
        *dst = EKeyCode::Escape;
    }
    break;
    }

    const bool is_success = (*dst != EKeyCode::End);
    return is_success;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------