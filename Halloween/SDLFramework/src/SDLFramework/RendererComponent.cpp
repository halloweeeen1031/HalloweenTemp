//------------------------------------------------------------------------------
/*! @file
 *  @brief      レンダラーコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/RendererComponent.h"

// framework
#include "SDLFramework/GraphicsSystem.h"
#include "SDLFramework/Passkey.h"
#include "SDLFramework/Renderer.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
RendererComponent::RendererComponent()
{
}
//------------------------------------------------------------------------------
RendererComponent::~RendererComponent()
{
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void RendererComponent::update()
{
    // 自信の描画処理をリクエスト
    const auto cmd = std::bind(&Self::drawRect_, this, std::placeholders::_1);
    GraphicsSystem::Get()->registerDraw(cmd, Passkey<RendererComponent>{});
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void RendererComponent::drawRect_(const Renderer* p_renderer)
{
    // デフォルトの描画カラー
    constexpr C4i cDefaultCoolor{.r = 255, .g = 255, .b = 255, .a = 255};

    if ( p_renderer )
    {
        p_renderer->drawRect(mRect, cDefaultCoolor);
    }
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------