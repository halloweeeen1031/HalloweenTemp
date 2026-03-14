//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL グラフィックシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/GraphicsSystem.h"

// framework
#include "SDLFramework/Renderer.h"
#include "SDLFramework/RendererComponent.h"
#include "SDLFramework/Window.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
GraphicsSystem::GraphicsSystem()
    : mpRenderer(std::make_unique<Renderer>())
{
}
//------------------------------------------------------------------------------
GraphicsSystem::~GraphicsSystem()
{
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
bool GraphicsSystem::initialize(Window* p_window)
{
    return mpRenderer->create(p_window);
}
//------------------------------------------------------------------------------
void GraphicsSystem::finalize()
{
    mpRenderer->destroy();
}
//------------------------------------------------------------------------------
void GraphicsSystem::update()
{
    mpRenderer->clear();

    // TODO() ゲームシーン全体の描画

    mpRenderer->present();
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
Renderer* GraphicsSystem::getRenderer(PassKey<RendererComponent>) const noexcept
{
    return mpRenderer.get();
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------