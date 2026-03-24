//------------------------------------------------------------------------------
/*! @file
 *  @brief      レンダラーコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/RendererComponent.h"

// framework
#include "SDLFramework/Actor.h"
#include "SDLFramework/EComponentId.h"
#include "SDLFramework/GraphicsSystem.h"
#include "SDLFramework/Passkey.h"
#include "SDLFramework/Renderer.h"
#include "SDLFramework/TransformComponent.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
namespace {
//------------------------------------------------------------------------------
//! デフォルトの描画カラー
constexpr C4i cDefaultColor{.r = 255, .g = 255, .b = 255, .a = 255};
//! デフォルトのサイズ
constexpr V2f cDefaultSize{.x = 5.f, .y = 5.f};
//------------------------------------------------------------------------------
}  //  namespace 
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
RendererComponent::RendererComponent(Actor* p_actor)
    : Super(p_actor)
    , mpActor(p_actor)
{
}
//------------------------------------------------------------------------------
RendererComponent::~RendererComponent() noexcept
{
}
//------------------------------------------------------------------------------
/*!
 *  更新処理
 */
//------------------------------------------------------------------------------
void RendererComponent::update()
{
    // 描画前に矩形情報を更新
    updateRect_();

    // 自身の描画処理をリクエスト
    const auto cmd = std::bind(&Self::draw_, this, std::placeholders::_1);
    GraphicsSystem::Get()->registerDraw(cmd, Passkey<RendererComponent>{});
}
//------------------------------------------------------------------------------
/*!
 *  パラメータ更新
 */
//------------------------------------------------------------------------------
void RendererComponent::updateRect_()
{
    if ( const auto* p_transform = mpActor->getComponent<TransformComponent>(EComponentId::Transform) )
    {
        mRect.x = p_transform->getPos().x;
        mRect.y = p_transform->getPos().y;

        mRect.width  = cDefaultSize.x * p_transform->getScale().x;
        mRect.height = cDefaultSize.y * p_transform->getScale().y;
    }
}
//------------------------------------------------------------------------------
/*!
 *  描画
 */
//------------------------------------------------------------------------------
void RendererComponent::draw_(Renderer* p_renderer)
{
    if ( p_renderer )
    {
        p_renderer->draw(mRect, cDefaultColor);
    }
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------