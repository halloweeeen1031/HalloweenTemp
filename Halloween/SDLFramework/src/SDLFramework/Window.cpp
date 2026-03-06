//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL フレームワーク
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/Window.h"

// framework
#include "SDLFramework/DebugMacroDefine.h"

// sdl3
#include <SDL3/SDL_video.h>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
Handle Window::getHandle() const noexcept
{
    return mHandle;
}
//------------------------------------------------------------------------------
bool Window::create(s32 width, s32 height)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateWindow
    mHandle = SDL_CreateWindow("SDL Framework", width, height, SDL_WINDOW_OPENGL);
    if ( mHandle )
    {
        return true;
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_GetError
    FW_LOG_ERROR("Could not create window. [{}]", SDL_GetError());
    return false;
}
//------------------------------------------------------------------------------
void Window::destroy()
{
    if ( auto* p_window = static_cast<SDL_Window*>(mHandle) )
    {
        // NOTE() https://wiki.libsdl.org/SDL3/SDL_DestroyWindow
        SDL_DestroyWindow(p_window);
    }
    mHandle = nullptr;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------