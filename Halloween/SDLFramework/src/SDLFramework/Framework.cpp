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
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  グラフィックシステム
 */
//------------------------------------------------------------------------------
/*!
 *  フレームワーク
 */
//------------------------------------------------------------------------------
Framework::Framework()
    : mpWindow(std::make_unique<Window>())
    , mpGraphicsSystem(std::make_unique<GraphicsSystem>())
{

}
//------------------------------------------------------------------------------
bool Framework::initialize()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_Init
    // TODO() Video の初期からグラフィックシステム側で行う
    if ( !SDL_Init(SDL_INIT_EVENTS | SDL_INIT_VIDEO) )
    {
        FW_LOG_ERROR("Failed to initialize the SDL Lib. [{}]", SDL_GetError());
        return false;
    }
    
    constexpr s32 cWindowWidth  = 1280; // ウインドウの横幅
    constexpr s32 cWindowHeight = 720;  // ウインドウの縦幅

    if ( !(mpWindow && mpWindow->create(cWindowWidth, cWindowHeight)) )
    {
        return false;
    }

    if ( !(mpGraphicsSystem && mpGraphicsSystem->createRenderer(mpWindow->getHandle())) )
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
    }

    if ( mpWindow )
    {
        mpWindow->destroy();
    }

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
    if ( !mpGraphicsSystem )
    {
        return;
    }

    mpGraphicsSystem->clear();

    // TODO() ゲームシーン全体の描画

    mpGraphicsSystem->present();
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
