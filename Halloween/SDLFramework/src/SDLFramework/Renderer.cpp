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
#include "SDLFramework/Window.h"

// sdl3
#include <SDL3/SDL_render.h>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  宣言
 */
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
    ~Impl()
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

private:
    SDL_Renderer* mpRenderer = nullptr; //! レンダラー
};
//------------------------------------------------------------------------------
/*!
 *  実装
 */
//------------------------------------------------------------------------------
/*!
 *  レンダラーの実体クラス
 */
//------------------------------------------------------------------------------
bool Renderer::Impl::create(Window* p_window)
{
    SDL_Window* p_sdl_window = nullptr;
    if ( p_window )
    {
        p_sdl_window = static_cast<SDL_Window*>(p_window->getHandle());
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateRenderer
    // 初期化するレンダリングドライバーは SDL に選択させる
    mpRenderer = SDL_CreateRenderer(p_sdl_window, NULL);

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
/*!*/
//------------------------------------------------------------------------------
void Renderer::Impl::clear()
{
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
 *  レンダラー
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
/*!*/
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
/*!*/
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
}  //  namespace halloween
//------------------------------------------------------------------------------