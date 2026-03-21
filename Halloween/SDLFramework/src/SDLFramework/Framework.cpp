//------------------------------------------------------------------------------
/*! @file
 *  @brief      フレームワーク
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/Framework.h"

// framework
#include "internal/FrameworkImpl.h"
#include "SDLFramework/GraphicsSystem.h"
#include "SDLFramework/TimeSystem.h"
#include "SDLFramework/Vector2.h"
#include "SDLFramework/Window.h"

// sdl3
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
    if ( !Impl::initialize() )
    {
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

    Impl::shutdown();
}
//------------------------------------------------------------------------------
/*!
 *  ゲームループ内の更新処理
 */
//------------------------------------------------------------------------------
void Framework::processInput_()
{
    if ( Impl::isQuit() )
    {
        mIsRunning = false;
    }

#if 0

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState
    // キーボードイベントをチェック
    const auto key_states = SDL_GetKeyboardState(NULL);
    if ( key_states[SDL_SCANCODE_ESCAPE] )
    {
        mIsRunning = false;
    }

#endif // 0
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
