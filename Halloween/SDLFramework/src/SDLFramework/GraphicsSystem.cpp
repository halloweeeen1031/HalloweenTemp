//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL グラフィックシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/GraphicsSystem.h"

// framework
#include "SDLFramework/DebugMacroDefine.h"

// sdl3
#include <SDL3/SDL_render.h>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  生成/破棄
 */
//------------------------------------------------------------------------------
bool GraphicsSystem::createRenderer(Handle window_handle)
{
    auto* p_window = static_cast<SDL_Window*>(window_handle);
    if ( !p_window )
    {
        FW_LOG_ERROR("Invalid window handle for rendering.");
        return false;
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateRenderer
    // 初期化するレンダリングドライバーは SDL に選択させる
    mHandle = SDL_CreateRenderer(p_window, NULL);
    FW_LOG_ERROR_UNLESS(mHandle, "Failed to create renderer. [{}]", SDL_GetError());

    return mHandle;
}
//------------------------------------------------------------------------------
void GraphicsSystem::destroyRenderer()
{
    if ( auto* p_renderer = static_cast<SDL_Renderer*>(mHandle) )
    {
        // NOTE() https://wiki.libsdl.org/SDL3/SDL_DestroyRenderer
        SDL_DestroyRenderer(p_renderer);
    }
    mHandle = nullptr;
}
//------------------------------------------------------------------------------
/*!
 *  描画更新
 */
//------------------------------------------------------------------------------
void GraphicsSystem::clear()
{
    auto* p_renderer = static_cast<SDL_Renderer*>(mHandle);
    if ( !p_renderer )
    {
        return;
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_RenderClear
    if ( !SDL_RenderClear(p_renderer) )
    {
        FW_LOG_ERROR("Failed to clear renderer. [{}]", SDL_GetError());
    }
}
//------------------------------------------------------------------------------
void GraphicsSystem::present()
{
    auto* p_renderer = static_cast<SDL_Renderer*>(mHandle);
    if ( !p_renderer )
    {
        return;
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_RenderPresent
    if ( !SDL_RenderPresent(p_renderer) )
    {
        FW_LOG_ERROR("Failed to present renderer. [{}]", SDL_GetError());
    }
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------