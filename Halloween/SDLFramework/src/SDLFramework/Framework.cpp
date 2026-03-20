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
#include "SDLFramework/TimeSystem.h"
#include "SDLFramework/Vector2.h"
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
    if ( !(TimeSystem::Get()->initialize()) )
    {
        return false;
    }

    // NOTE() 仮にここでゲームオブジェクトを生成する
    mpTopWall    = std::make_unique<RendererComponent>();
    mpBottomWall = std::make_unique<RendererComponent>();
    mpRightWall = std::make_unique<RendererComponent>();
    mpPaddle     = std::make_unique<RendererComponent>();
    mpBall       = std::make_unique<RendererComponent>();
    {
        constexpr V2f cHorizontalWallSize{.x = cWindowWidth, .y = 15.f}; // 上下にある壁サイズ
        constexpr V2f cVerticalWallSize{.x = 15.f, .y = cWindowHeight};  // 左右にある壁サイズ
        constexpr V2f cPaddleSize{.x = 10.f, .y = 100.f};                // パドルサイズ
        constexpr V2f cBallSize{.x = 15.f, .y = 15.f};                   // ボールサイズ

        const f32 top_wall_pos_y = (cWindowHeight - cHorizontalWallSize.y) / 2.f;
        mpTopWall->setRect({.x = 0.f, .y = top_wall_pos_y, .width = cHorizontalWallSize.x, .height = cHorizontalWallSize.y});
        mpBottomWall->setRect({.x = 0.f, .y = -top_wall_pos_y, .width = cHorizontalWallSize.x, .height = cHorizontalWallSize.y});

        const f32 right_wall_pos_x = (cWindowWidth - cVerticalWallSize.x) / 2.f;
        mpRightWall->setRect({.x = right_wall_pos_x, .y = 0.f, .width = cVerticalWallSize.x, .height = cVerticalWallSize.y});

        const f32 paddle_pos_x = -(cWindowWidth - cPaddleSize.x) / 2.f;
        mpPaddle->setRect({.x = paddle_pos_x, .y = 0.f, .width = cPaddleSize.x, .height = cPaddleSize.y});
        mpBall->setRect({.x = 0.f, .y = 0.f, .width = cBallSize.x, .height = cBallSize.y});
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

    // パドルの移動方向を設定
    mPaddleDir = 0.f;
    if ( key_states[SDL_SCANCODE_W] )
    {
        mPaddleDir = 1.f;
    }
    if ( key_states[SDL_SCANCODE_S] )
    {
        mPaddleDir = -1.f;
    }
}
//------------------------------------------------------------------------------
void Framework::updateGame_()
{
    TimeSystem::Get()->update();

    // パドルを移動
    Rect paddle_rect = mpPaddle->getRect();
    {
        constexpr f32 cMoveSpeed = 300.f; // パドルの移動速度
        paddle_rect.y += mPaddleDir * cMoveSpeed * TimeSystem::Get()->getDeltaTime();
    }
    mpPaddle->setRect(paddle_rect);

    mpTopWall->update();
    mpBottomWall->update();
    mpRightWall->update();
    mpPaddle->update();
    mpBall->update();
}
//------------------------------------------------------------------------------
void Framework::generateOutput_()
{
    GraphicsSystem::Get()->update();
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
