//------------------------------------------------------------------------------
/*! @file
 *  @brief      フレームワーク
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/Framework.h"

// framework
#include "SDLFramework/DebugMacroDefine.h"
#include "SDLFramework/GraphicsSystem.h"
#include "SDLFramework/RendererComponent.h"
#include "SDLFramework/TimeSystem.h"
#include "SDLFramework/Vector2.h"
#include "SDLFramework/Window.h"

// sdl3
#include <SDL3/SDL.h>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
namespace {
//------------------------------------------------------------------------------
//! ウインドウサイズ
constexpr V2i cWindowSize{.x = 1280, .y = 720};
//------------------------------------------------------------------------------
}  //  namespace 
//------------------------------------------------------------------------------
/*!
 *  @brief コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
Framework::Framework()
    : mpWindow(std::make_unique<Window>())
{
}
//------------------------------------------------------------------------------
Framework::~Framework()
{
}
//------------------------------------------------------------------------------
/*!
 *  初期化 / ゲームループ / 終了
 */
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
    
    if ( !(mpWindow->create(cWindowSize)) )
    {
        return false;
    }

    if ( !(GraphicsSystem::Get()->initialize(mpWindow.get())) )
    {
        return false;
    }
    if ( !(TimeSystem::Get()->initialize()) )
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
    TimeSystem::Get()->finalize();
    GraphicsSystem::Get()->finalize();

    mpWindow->destroy();

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_Quit
    SDL_Quit();
}
//------------------------------------------------------------------------------
/*!
 *  ゲームループ内の更新処理
 */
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
    TimeSystem::Get()->update();
}
//------------------------------------------------------------------------------
void Framework::generateOutput_()
{
    GraphicsSystem::Get()->update();
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
