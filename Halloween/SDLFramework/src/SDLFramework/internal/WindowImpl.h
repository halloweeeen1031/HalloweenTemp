//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL ウインドウ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Config.h"
#include "SDLFramework/Window.h"
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
class SDL_Window;
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Window::Impl final
{
public:
    /*!
     *  @brief  コンストラクタです。
     */
    Impl() = default;

    /*!
     *  @brief  デストラクタです。
     */
    ~Impl() noexcept;

public:
    /*!
     *  @brief  ウインドウが有効か取得します。
     *  @return 有効な場合は true を返します。
     */
    bool isValid() const noexcept
    {
        const bool is_valid = mpWindow != nullptr;
        return is_valid;
    }

    /*!
     *  @brief  ウインドウを取得します。
     *  @return SDL ライブラリのウインドウを返します。
     */
    SDL_Window* get() const noexcept
    {
        return mpWindow;
    }

public:
    /*!
     *  @brief     ウインドウを生成します。
     *  @param[in] size ウインドウのサイズ
     *  @return    ウインドウの新規生成に成功した場合は true を返します。
     */
    bool create(const V2i& size);

    /*!
     *  @brief ウインドウを破棄します。
     */
    void destroy();

private:
    SDL_Window* mpWindow = nullptr; //! ウインドウ
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------