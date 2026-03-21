//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL 入力システム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"
#include "SDLFramework/Config.h"
#include "SDLFramework/InputSystem.h"
#include "SDLFramework/KeyCode.h"

//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
#include <SDL3/SDL_scancode.h>
//------------------------------------------------------------------------------
#endif // FW_FEATURE_SDL
//------------------------------------------------------------------------------

// std
#include <bitset>
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class InputSystem::Impl final
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    Impl() = default;

    /*!
     *  @brief デストラクタです。
     */
    ~Impl() noexcept = default;

public:
    /*!
     *  @brief  SDL ライブラリの入力システムを初期化処理です。
     *  @return 成功した場合は true を返します。
     */
    bool initialize();

    /*!
     *  @brief キーの状態を更新します。
     */
    void update();

    /*!
     *  @brief SDL ライブラリの入力システムの終了処理です。
     */
    void finalize();

public:
    /*!
     *  @brief     指定キーが押されているか取得します。
     *  @param[in] key_code キーコード
     *  @return    押されている場合は true を返します。
     */
    bool isPressed(EKeyCode key_code) const noexcept;

private:
    //! キーの状態を保持するビットセット
    std::bitset<SDL_SCANCODE_COUNT> mKeyFlags{0};
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------