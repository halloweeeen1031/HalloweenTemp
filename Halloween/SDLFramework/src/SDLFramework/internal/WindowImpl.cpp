//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL ウインドウ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
 //------------------------------------------------------------------------------
#include "WindowImpl.h"

// sdl3
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
#include <SDL3/SDL_video.h>
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
Window::Impl::~Impl() noexcept
{
    destroy();
}
//------------------------------------------------------------------------------
/*!
 *  生成 / 破棄
 */
//------------------------------------------------------------------------------
bool Window::Impl::create(const V2i& size)
{
    // NOTE() 既に生成されているウインドウは破棄するか検討
    if ( isValid() )
    {
        FW_LOG_WARNING("Window has already been created.");
        return false;
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateWindow
    mpWindow = SDL_CreateWindow("SDL Framework", size.x, size.y, SDL_WINDOW_OPENGL);

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_GetError
    FW_LOG_ERROR_UNLESS(mpWindow, "Could not create window. [{}]", SDL_GetError());

    return isValid();
}
//------------------------------------------------------------------------------
void Window::Impl::destroy()
{
    if ( mpWindow )
    {
        // NOTE() https://wiki.libsdl.org/SDL3/SDL_DestroyWindow
        SDL_DestroyWindow(mpWindow);
    }

    mpWindow = nullptr;
}
//------------------------------------------------------------------------------
#endif  // FW_FEATURE_SDL
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------