//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// NOTE() アプリ側の実装
#include <SDLFramework/Actor.h>
#include <SDLFramework/EComponentId.h>
#include <SDLFramework/RendererComponent.h>
#include <SDLFramework/TransformComponent.h>

// sdl
#include <SDLFramework/Framework.h>

// std
#include <memory>
//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    using namespace halloween;
    if ( auto p_framework = std::make_unique<Framework>() )
    {
        if ( p_framework->initialize() )
        {
            // 横軸の端
            constexpr f32 cMaxPosX = 640.f;
            constexpr f32 cMinPosX = -640.f;

            // 縦軸の端
            constexpr f32 cMaxPosY = 360.f;
            constexpr f32 cMinPosY = -360.f;

            // 壁を描画
            auto top_wall = std::make_unique<Actor>();
            {
                top_wall->addComponent<RendererComponent>(EComponentId::Renderer);
                top_wall->addComponent<TransformComponent>(EComponentId::Transform);
                
                auto* p_transform = top_wall->getComponent<TransformComponent>(EComponentId::Transform);
                p_transform->setPos({.x = 0.f, .y = cMaxPosY - 7.5f});
                p_transform->setScale({.x = 256.f, .y = 3.f});
            }
            auto bottom_wall = std::make_unique<Actor>();
            {
                bottom_wall->addComponent<RendererComponent>(EComponentId::Renderer);
                bottom_wall->addComponent<TransformComponent>(EComponentId::Transform);

                auto* p_transform = bottom_wall->getComponent<TransformComponent>(EComponentId::Transform);
                p_transform->setPos({.x = 0.f, .y = cMinPosY + 7.5f});
                p_transform->setScale({.x = 256.f, .y = 3.f});
            }
            auto right_wall = std::make_unique<Actor>();
            {
                right_wall->addComponent<RendererComponent>(EComponentId::Renderer);
                right_wall->addComponent<TransformComponent>(EComponentId::Transform);

                auto* p_transform = right_wall->getComponent<TransformComponent>(EComponentId::Transform);
                p_transform->setPos({.x = cMaxPosX - 7.5f, .y = 0.f});
                p_transform->setScale({.x = 3.f, .y = 152.f});
            }

            auto ball_wall = std::make_unique<Actor>();
            {
                ball_wall->addComponent<RendererComponent>(EComponentId::Renderer);
                ball_wall->addComponent<TransformComponent>(EComponentId::Transform);

                auto* p_transform = ball_wall->getComponent<TransformComponent>(EComponentId::Transform);
                p_transform->setScale({.x = 2.f, .y = 2.f});
            }

            auto paddle_wall = std::make_unique<Actor>();
            {
                paddle_wall->addComponent<RendererComponent>(EComponentId::Renderer);
                paddle_wall->addComponent<TransformComponent>(EComponentId::Transform);

                auto* p_transform = paddle_wall->getComponent<TransformComponent>(EComponentId::Transform);
                p_transform->setPos({.x = cMinPosX + 5.f, .y = 0.f});
                p_transform->setScale({.x = 2.f, .y = 15.f});
            }

            p_framework->runLoop();
        }

        p_framework->shutdown();
    }
    
    return 0;
}
//------------------------------------------------------------------------------
