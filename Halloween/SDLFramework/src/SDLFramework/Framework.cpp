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
#include "SDLFramework/ActorSystem.h"
#include "SDLFramework/GraphicsSystem.h"
#include "SDLFramework/InputSystem.h"
#include "SDLFramework/KeyCode.h"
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
    if ( !Impl::Initialize() )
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
    if ( !(InputSystem::Get()->initialize()) )
    {
        return false;
    }
    if ( !(ActorSystem::Get()->initialize()) )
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
    ActorSystem::Get()->finalize();
    InputSystem::Get()->finalize();
    TimeSystem::Get()->finalize();
    GraphicsSystem::Get()->finalize();

    mpWindow->destroy();

    Impl::Shutdown();
}
//------------------------------------------------------------------------------
/*!
 *  ゲームループ内の更新処理
 */
//------------------------------------------------------------------------------
void Framework::processInput_()
{
    TimeSystem::Get()->update();

    if ( Impl::IsQuit() )
    {
        mIsRunning = false;
    }

    InputSystem::Get()->update();

    if ( InputSystem::Get()->isPressed(EKeyCode::Escape) )
    {
        mIsRunning = false;
    }
}
//------------------------------------------------------------------------------
void Framework::updateGame_()
{
    ActorSystem::Get()->update();
}
//------------------------------------------------------------------------------
void Framework::generateOutput_()
{
    GraphicsSystem::Get()->update();
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
