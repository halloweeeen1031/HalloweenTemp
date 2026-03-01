//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL フレームワーク
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
 //------------------------------------------------------------------------------
#include "SDLFramework/Framework.h"

// framework
#include "SDLFramework/DebugMacroDefine.h"

// sdl3
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  クラス
 */
//------------------------------------------------------------------------------
class Window final
{
public:
    /*!
     *  @brief  コンストラクタです。
     */
    Window() = default;

    /*!
     *  @brief  デストラクタです。
     */
    ~Window() = default;

public:
    /*!
     *  @brief  ウインドウのハンドルを取得します。
     *  @return ハンドルを返します。
     */
    Handle getHandle() const noexcept;

public:
    /*!
     *  @brief     ウインドウの作成します。
     *  @param[in] rect ウインドウの位置とサイズを表す矩形
     *  @return    成功した場合は true を返し、それ以外は false を返します。
     */
    bool create(const SDL_Rect& rect);

    /*!
     *  @brief  ウインドウの破棄します。
     */
    void destroy();

private:
    SDL_Window* mpWindow = nullptr; //! SDL ウインドウ
};
//------------------------------------------------------------------------------
class GraphicsSystem final
{
public:
    /*!
     *  @brief  コンストラクタです。
     */
    GraphicsSystem() = default;

    /*!
     *  @brief  デストラクタです。
     */
    ~GraphicsSystem() = default;

public:
    /*!
     *  @brief     レンダラーを作成します。
     *  @param[in] 描画先ウインドウのハンドル
     *  @return    成功した場合は true を返し、それ以外は false を返します。
     */
    bool createRenderer(Handle window);

    /*!
     *  @brief  レンダラーを破棄します。
     */
    void destroyRenderer();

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
 *  ウインドウ
 */
//------------------------------------------------------------------------------
Handle Window::getHandle() const noexcept
{
    return mpWindow;
}
//------------------------------------------------------------------------------
bool Window::create(const SDL_Rect& rect)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateWindow
    mpWindow = SDL_CreateWindow("SDL Framework", rect.w, rect.h, SDL_WINDOW_OPENGL);
    if (mpWindow)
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
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_DestroyWindow
    SDL_DestroyWindow(mpWindow);
    mpWindow = nullptr;
}
//------------------------------------------------------------------------------
/*!
 *  グラフィックシステム
 */
 //------------------------------------------------------------------------------
bool GraphicsSystem::createRenderer(Handle window)
{
    auto* p_window = static_cast<SDL_Window*>(window);
    if ( !p_window )
    {
        FW_LOG_ERROR("Invalid window handle for rendering.");
        return false;
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateRenderer
    // 初期化するレンダリングドライバーは SDL に選択させる
    mpRenderer = SDL_CreateRenderer(p_window, NULL);
    if ( mpRenderer )
    {
        return true;
    }

    FW_LOG_ERROR("Failed to create renderer. [{}]", SDL_GetError());
    return false;
}
//------------------------------------------------------------------------------
void GraphicsSystem::destroyRenderer()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_DestroyRenderer
    SDL_DestroyRenderer(mpRenderer);
    mpRenderer = nullptr;
}
//------------------------------------------------------------------------------
void GraphicsSystem::clear()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_RenderClear
    if ( !SDL_RenderClear(mpRenderer) )
    {
        FW_LOG_ERROR("Failed to clear renderer. [{}]", SDL_GetError());
    }
}
//------------------------------------------------------------------------------
void GraphicsSystem::present()
{   
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_RenderPresent
    if ( !SDL_RenderPresent(mpRenderer) )
    {
        FW_LOG_ERROR("Failed to present renderer. [{}]", SDL_GetError());
    }
}
//------------------------------------------------------------------------------
/*!
 *  フレームワーク
 */
//------------------------------------------------------------------------------
bool Framework::initialize()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_Init
    // TODO() Video の初期からグラフィックシステム側で行う
    if ( !(SDL_Init(SDL_INIT_EVENTS | SDL_INIT_VIDEO)) )
    {
        FW_LOG_ERROR("Failed to initialize the SDL Lib. [{}]", SDL_GetError());
        return false;
    }

    mpWindow = new Window();
    SDL_assert(mpWindow);
    
    if ( !(mpWindow->create({.x = 0, .y = 0, .w = 1280, .h = 720})) )
    {
        return false;
    }

    mpGraphicsSystem = new GraphicsSystem();
    SDL_assert(mpGraphicsSystem);

    if ( !(mpGraphicsSystem->createRenderer(mpWindow->getHandle())) )
    {
        return false;
    }

    // SDL ライブラリの初期化に成功
    return true;
}
//------------------------------------------------------------------------------
void Framework::runLoop()
{
    while ( mIsRunning )
    {
        processInput_();

        updateGame_();

        generateOutput_();
    }
}
//------------------------------------------------------------------------------
void Framework::shutdown()
{
    if ( mpGraphicsSystem )
    {
        mpGraphicsSystem->destroyRenderer();
        delete mpGraphicsSystem;
    }
    mpGraphicsSystem = nullptr;

    if ( mpWindow )
    {
        mpWindow->destroy();
        delete mpWindow;
    }
    mpWindow = nullptr;

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_Quit
    SDL_Quit();
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void Framework::processInput_()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_PollEvent
    // TODO() 入力システム側でイベント処理を行う
    SDL_Event event;
    while ( SDL_PollEvent(&event) )
    {
        switch ( event.type )
        {
        case SDL_EVENT_QUIT:
        {
            mIsRunning = false;
        }
        break;
        }
    }

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState
    // キーボードイベントをチェック
    const auto key_states = SDL_GetKeyboardState(NULL);
    if ( key_states[SDL_SCANCODE_ESCAPE] )
    {
        mIsRunning = false;
    }
}
//------------------------------------------------------------------------------
void Framework::updateGame_()
{

}
//------------------------------------------------------------------------------
void Framework::generateOutput_()
{
    mpGraphicsSystem->clear();

    // TODO() ゲームシーン全体の描画

    mpGraphicsSystem->present();
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
