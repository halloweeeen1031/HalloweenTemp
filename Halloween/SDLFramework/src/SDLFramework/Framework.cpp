//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL フレームワーク
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
 //------------------------------------------------------------------------------
#pragma once
#include "SDLFramework/Framework.h"

// sdl3
#include <SDL3/SDL.h>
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
     *  @brief  コンストラクタ
     */
    Window() = default;

    /*!
     *  @brief  デストラクタ
     */
    ~Window() = default;

public:
    /*!
     *  @brief     ウインドウの作成
     *  @param[in] rect ウインドウの位置とサイズを表す矩形
     *  @return    成功した場合は true を返し、それ以外は false を返します。
     */
    bool create(const SDL_Rect& rect);

    /*!
     *  @brief  ウインドウの破棄
     */
    void destroy();

private:
    SDL_Window* mpWindow = nullptr; //! SDL ウインドウ
};
//------------------------------------------------------------------------------
/*!
 *  ウインドウ
 */
//------------------------------------------------------------------------------
bool Window::create(const SDL_Rect& rect)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateWindow
    mpWindow = SDL_CreateWindow("SDL Framework", rect.w, rect.h, SDL_WINDOW_OPENGL);
    if (mpWindow)
    {
        // ウインドウの作成に成功
        return true;
    }

#if _DEBUG

    SDL_LogError(SDL_LOG_CATEGORY_SYSTEM,
             "Could not create window. [%s]\n",
             SDL_GetError());

#endif // _DEBUG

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
 *  フレームワーク
 */
//------------------------------------------------------------------------------
bool Framework::initialize()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_Init
    // TODO() Video の初期からグラフィックシステム側で行う
    if ( !(SDL_Init(SDL_INIT_EVENTS | SDL_INIT_VIDEO)) )
    {
#if _DEBUG

        // NOTE() https://wiki.libsdl.org/SDL3/SDL_LogError
        // NOTE() https://wiki.libsdl.org/SDL3/SDL_GetError
        SDL_LogError(SDL_LOG_CATEGORY_SYSTEM,
                 "Failed to initialize the SDL Lib. [%s]\n",
                 SDL_GetError());

#endif // _DEBUG

        return false;
    }

    mpWindow = new Window();
    SDL_assert(mpWindow);
    
    // ウインドウの作成
    if ( !(mpWindow->create({.x = 0, .y = 0, .w = 1280, .h = 720})) )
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

}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------