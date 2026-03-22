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

// std
#include <unordered_map>
#include <unordered_set>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
namespace {
//------------------------------------------------------------------------------
//! キーコードとスキャンコードの対応テーブル
static const std::unordered_map<EKeyCode, std::unordered_set<SDL_Scancode>> cScancodeTable{
    { EKeyCode::Escape, { SDL_SCANCODE_ESCAPE } },
    { EKeyCode::Up,     { SDL_SCANCODE_W, SDL_SCANCODE_UP } },
    { EKeyCode::Down,   { SDL_SCANCODE_S, SDL_SCANCODE_DOWN } },
    { EKeyCode::Left,   { SDL_SCANCODE_A, SDL_SCANCODE_LEFT } },
    { EKeyCode::Right,  { SDL_SCANCODE_D, SDL_SCANCODE_RIGHT } }
};
//------------------------------------------------------------------------------
template<Enum T>
T& operator++(T& value) noexcept
{
    value = static_cast<T>(ToU32(value) + 1);
    return value;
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

    for ( auto& [key_code, scancode_set] : cScancodeTable )
    {
        // 対応するスキャンコードのいずれかが押されているか
        bool is_pressed = false;
        for ( auto&& scancode : scancode_set )
        {
            is_pressed |= key_states[scancode];
        }

        // キーコードに対応するアクションを更新する
        auto& action = mActionTable.at(key_code);
        action.update(is_pressed);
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
}  //  namespace halloween
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------