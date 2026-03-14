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
#include "SDLFramework/GraphicsSystem.h"
#include "SDLFramework/RendererComponent.h"
#include "SDLFramework/Window.h"

// sdl3
#include <SDL3/SDL.h>
//------------------------------------------------------------------------------
namespace {
//------------------------------------------------------------------------------
constexpr halloween::s32 cWindowWidth  = 1280; // ウインドウの横幅
constexpr halloween::s32 cWindowHeight = 720;  // ウインドウの縦幅
//------------------------------------------------------------------------------
}  //  namespace 
//------------------------------------------------------------------------------
namespace halloween {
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
bool Framework::initialize()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_Init
    // TODO() Video の初期からグラフィックシステム側で行う
    if ( !SDL_Init(SDL_INIT_EVENTS | SDL_INIT_VIDEO) )
    {
        FW_LOG_ERROR("Failed to initialize the SDL Lib. [{}]", SDL_GetError());
        return false;
    }
    
    if ( !(mpWindow->create(cWindowWidth, cWindowHeight)) )
    {
        return false;
    }

    if ( !(GraphicsSystem::Get()->initialize(mpWindow.get())) )
    {
        return false;
    }

    // NOTE() 仮にここでゲームオブジェクトを生成する
    mpTopWall    = std::make_unique<RendererComponent>();
    mpBottomWall = std::make_unique<RendererComponent>();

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
    GraphicsSystem::Get()->finalize();

    mpWindow->destroy();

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
    constexpr f32 cWallWidth  = 1280.f;  // 壁の幅
    constexpr f32 cWallHeight = 15.f;    // 壁の高さ

    Rectf wall_rect{.x = 0.f, .width = cWallWidth, .height = cWallHeight};

    wall_rect.y = (cWindowHeight - wall_rect.height) / 2.f;
    mpTopWall->setRect(wall_rect);
    mpTopWall->update();

    wall_rect.y = -(cWindowHeight - wall_rect.height) / 2.f;
    mpBottomWall->setRect(wall_rect);
    mpBottomWall->update();
}
//------------------------------------------------------------------------------
void Framework::generateOutput_()
{
    GraphicsSystem::Get()->update();
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
