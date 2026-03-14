//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL レンダラー
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/Renderer.h"

// framework
#include "SDLFramework/DebugMacroDefine.h"
#include "SDLFramework/Vector2.h"
#include "SDLFramework/Window.h"

// sdl3
#include <SDL3/SDL_render.h>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Renderer::Impl final
{
public:
    /*!
     *  @brief  コンストラクタです。
     */
    Impl() = default;

    /*!
     *  @brief  デストラクタです。
     */
    ~Impl() noexcept
    {
        destroy();
    }

public:
    /*!
     *  @brief  レンダラーが有効か取得します。
     *  @return 有効な場合は true を返します。
     */
    bool isValid() const noexcept
    {
        const bool is_valid = mpRenderer;
        return is_valid;
    }

public:
    /*!
     *  @brief     レンダラーを作成します。
     *  @param[in] 描画先ウインドウ
     *  @return    成功した場合は true を返し、それ以外は false を返します。
     */
    bool create(Window* p_window);

    /*!
     *  @brief  レンダラーを破棄します。
     */
    void destroy();

public:
    /*!
     *  @brief 描画をクリアします。
     *
     *  新しいフレームの描画を開始する前に呼び出してください。
     */
    void clear();

    /*!
     *  @brief  バッファを入れ替えます。
     *
     *  画面を更新します。
     */
    void present();

public:
    /*!
     *  @brief     矩形を描画します。
     *  @param[in] rect  矩形
     *  @param[in] color 描画カラー
     */
    void drawRect(const Rectf& rect, const C4i& color) const;

private:
    /*!
     *  @brief  ウインドウサイズを取得します。
     *  @return ウインドウサイズを返します。
     */
    V2f getWindowSize_() const noexcept;

    /*!
     *  @brief     SDL の矩形情報 (左上が 0, 0) に変換します。
     *  @param[in] src フレームワークの矩形情報 (ウインドウの中央が 0, 0)
     *  @return    変換結果を返します。
     */
    SDL_FRect convert_(const Rectf& src) const noexcept;

private:
    SDL_Window*   mpWindow   = nullptr; //! ウインドウ
    SDL_Renderer* mpRenderer = nullptr; //! レンダラー
};
//------------------------------------------------------------------------------
/*!
 *  レンダラーの実体クラス
 */
//------------------------------------------------------------------------------
/*!
  *  生成 / 破棄
  */
//------------------------------------------------------------------------------
bool Renderer::Impl::create(Window* p_window)
{
    mpWindow = nullptr;
    if ( p_window )
    {
        mpWindow = static_cast<SDL_Window*>(p_window->getHandle());
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateRenderer
    // 初期化するレンダリングドライバーは SDL に選択させる
    mpRenderer = SDL_CreateRenderer(mpWindow, NULL);

    FW_LOG_ERROR_UNLESS(mpRenderer, "Failed to create renderer. [{}]", SDL_GetError());

    return isValid();
}
//------------------------------------------------------------------------------
void Renderer::Impl::destroy()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_DestroyRenderer
    SDL_DestroyRenderer(mpRenderer);

    mpRenderer = nullptr;
}
//------------------------------------------------------------------------------
/*!
 *  更新
 */
//------------------------------------------------------------------------------
void Renderer::Impl::clear()
{
    constexpr C4i cClearColor{.r = 0, .g = 0, .b = 0, .a = 255}; // クリアするカラー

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
void Renderer::Impl::drawRect(const Rectf& rect, const C4i& color) const
{
    if ( !SDL_SetRenderDrawColor(mpRenderer, color.r, color.g, color.b, color.a) )
    {
        FW_LOG_ERROR("Failed to set render draw color. [{}]", SDL_GetError());
    }

    const SDL_FRect sdl_rect = convert_(rect);
    if ( !SDL_RenderFillRect(mpRenderer, &sdl_rect) )
    {
        FW_LOG_ERROR("Failed to render fill rect. [{}]", SDL_GetError());
    }
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
V2f Renderer::Impl::getWindowSize_() const noexcept
{
    s32 width  = 0;
    s32 height = 0;
    if ( !SDL_GetWindowSize(mpWindow, &width, &height) )
    {
        FW_LOG_ERROR("Failed to get window size. [{}]", SDL_GetError());
    }

    const V2f size{.x = static_cast<f32>(width), .y = static_cast<f32>(height)};
    return size;
}
//------------------------------------------------------------------------------
SDL_FRect Renderer::Impl::convert_(const Rectf& src) const noexcept
{
    const auto      window_size = getWindowSize_();
    const SDL_FRect dst
    {
        .x = ((window_size.x - src.width) / 2.f) + src.x,
        .y = ((window_size.y - src.height) / 2.f) - src.y,
        .w = src.width,
        .h = src.height
    };
    return dst;
}
//------------------------------------------------------------------------------
/*!
 *  レンダラー
 */
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
Renderer::Renderer()
    : mpImpl(std::make_unique<Impl>())
{
}
//------------------------------------------------------------------------------
Renderer::~Renderer()
{
}
//------------------------------------------------------------------------------
/*!
 *  生成 / 破棄
 */
//------------------------------------------------------------------------------
bool Renderer::create(Window* p_window)
{
    if ( mpImpl->isValid() )
    {
        FW_LOG_WARNING("Renderer has already been created.");
        return true;
    }

    return mpImpl->create(p_window);
}
//------------------------------------------------------------------------------
void Renderer::destroy()
{
    if ( !(mpImpl->isValid()) )
    {
        FW_LOG_WARNING("Renderer has not been created.");
        return;
    }

    mpImpl->destroy();
}
//------------------------------------------------------------------------------
/*!
 *  更新
 */
//------------------------------------------------------------------------------
void Renderer::clear()
{
    if ( !(mpImpl->isValid()) )
    {
        return;
    }

    mpImpl->clear();
}
//------------------------------------------------------------------------------
void Renderer::present()
{
    if ( !(mpImpl->isValid()) )
    {
        return;
    }

    mpImpl->present();
}
//------------------------------------------------------------------------------
/*!
 *  描画
 */
//------------------------------------------------------------------------------
void Renderer::drawRect(const Rectf& rect, const C4i& color) const
{
    if ( !(mpImpl->isValid()) )
    {
        return;
    }

    mpImpl->drawRect(rect, color);
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------