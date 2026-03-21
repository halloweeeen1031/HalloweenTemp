//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL レンダラー
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
 //------------------------------------------------------------------------------
#include "RendererImpl.h"

// framework
#include "SDLFramework/Window.h"

// sdl3
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
#include <SDL3/SDL_render.h>
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
namespace {
//------------------------------------------------------------------------------
//! クリアする際の描画カラー
constexpr C4i cClearColor{.r = 0, .g = 0, .b = 0, .a = 255};
//! ウインドウサイズの無効値
constexpr V2f cInvalidWindowSize{.x = 0.f, .y = 0.f}; // NOTE() ウインドウがないためゼロ
//------------------------------------------------------------------------------
}  //  namespace 
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
Renderer::Impl::~Impl() noexcept
{
    destroy();
}
//------------------------------------------------------------------------------
/*!
 *  生成 / 破棄
 */
//------------------------------------------------------------------------------
bool Renderer::Impl::create(Window* p_window)
{
    FW_LOG_WARNING_UNLESS(p_window, "Target window is nullptr.");

    // NOTE() 既に生成されているレンダラーは破棄するか検討
    if ( isValid() )
    {
        FW_LOG_WARNING("Renderer has already been created.");
        return false;
    }

    if ( p_window )
    {
        if ( auto* p_target_window = static_cast<SDL_Window*>(p_window->getHandle()) )
        {
            // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateRenderer
            // 初期化するレンダリングドライバーは SDL に選択させる
            mpRenderer = SDL_CreateRenderer(p_target_window, NULL);
        }
    }

    FW_LOG_ERROR_UNLESS(mpRenderer, "Failed to create renderer. [{}]", SDL_GetError());

    return isValid();
}
//------------------------------------------------------------------------------
void Renderer::Impl::destroy()
{
    if ( mpRenderer )
    {
        // NOTE() https://wiki.libsdl.org/SDL3/SDL_DestroyRenderer
        SDL_DestroyRenderer(mpRenderer);
    }

    mpRenderer = nullptr;
}
//------------------------------------------------------------------------------
/*!
 *  更新
 */
 //------------------------------------------------------------------------------
void Renderer::Impl::clear()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_SetRenderDrawColor
    if ( !SDL_SetRenderDrawColor(mpRenderer, cClearColor.r, cClearColor.g, cClearColor.b, cClearColor.a) )
    {
        FW_LOG_ERROR("Failed to set render draw color. [{}]", SDL_GetError());
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_RenderClear
    if ( !SDL_RenderClear(mpRenderer) )
    {
        FW_LOG_ERROR("Failed to clear renderer. [{}]", SDL_GetError());
    }
}
//------------------------------------------------------------------------------
void Renderer::Impl::present()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_RenderPresent
    if ( !SDL_RenderPresent(mpRenderer) )
    {
        FW_LOG_ERROR("Failed to present renderer. [{}]", SDL_GetError());
    }
}
//------------------------------------------------------------------------------
/*!
 *  描画
 */
//------------------------------------------------------------------------------
void Renderer::Impl::draw(const Rectf& rect, const C4i& color)
{
    if ( !SDL_SetRenderDrawColor(mpRenderer, color.r, color.g, color.b, color.a) )
    {
        FW_LOG_ERROR("Failed to set render draw color. [{}]", SDL_GetError());
    }

    // 描画する矩形を SDL ライブラリの矩形に変換
    SDL_FRect sdl_rect{};
    if ( !convert(rect, &sdl_rect) )
    {
        FW_LOG_ERROR("Failed to convert rect.");
        return;
    }

    if ( !SDL_RenderFillRect(mpRenderer, &sdl_rect) )
    {
        FW_LOG_ERROR("Failed to render fill rect. [{}]", SDL_GetError());
    }
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
V2f Renderer::Impl::getWindowSize_() const
{
    // 描画先のウインドウを取得
    SDL_Window* p_window = SDL_GetRenderWindow(mpRenderer);
    if ( !p_window )
    {
        FW_LOG_ERROR("Failed to get window. [{}]", SDL_GetError());
        return cInvalidWindowSize;
    }

    // 描画先のウインドウの幅、高さを取得
    if ( s32 width = 0, height = 0; 
        SDL_GetWindowSize(p_window, &width, &height) )
    {
        const V2f size{.x = ToF32(width), .y = ToF32(height)};
        return size;
    }

    FW_LOG_ERROR("Failed to get window size. [{}]", SDL_GetError());
    return cInvalidWindowSize;
}
//------------------------------------------------------------------------------
bool Renderer::Impl::convert(const Rectf& src, SDL_FRect* dst) const
{
    if ( !dst )
    {
        FW_LOG_ERROR("dst is nullptr.");
        return false;
    }

    const V2f window_size = getWindowSize_();

    dst->x = ((window_size.x - src.width) / 2.f) + src.x;
    dst->y = ((window_size.y - src.height) / 2.f) - src.y;
    dst->w = src.width;
    dst->h = src.height;

    return true;
}
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------