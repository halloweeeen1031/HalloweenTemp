//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL 入力システム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Config.h"
#include "SDLFramework/InputAction.h"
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
#include <unordered_map>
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
    Impl();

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
     *  @brief     指定キーが押されたか取得します。
     *  @param[in] key_code キーコード
     *  @return    入力が開始された場合は true を返します。
     */
    bool isPressed(EKeyCode key_code) const noexcept;

    /*!
     *  @brief     指定キーが押されているか取得します。
     *  @param[in] key_code キーコード
     *  @return    入力が継続している場合は true を返します。
     */
    bool isHold(EKeyCode key_code) const noexcept;

    /*!
     *  @brief     指定キーが押されているか取得します。
     *  @param[in] key_code キーコード
     *  @return    入力を終了した場合は true を返します。
     */
    bool isReleased(EKeyCode key_code) const noexcept;

private:
    /*!
     *  @brief          SDL ライブラリのスキャンコードをキーコードに変換します。
     *  @param[in] src  変換元のスキャンコード
     *  @param[out] dst 変換先のキーコード
     *  @return         変換に成功した場合は true を返します。
     */
    bool convert(SDL_Scancode src, EKeyCode* dst) const noexcept;

private:
    std::unordered_map<EKeyCode, InputAction> mActionTable; //! アクションテーブル
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------