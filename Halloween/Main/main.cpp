//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// NOTE() アプリ側の実装
#include <SDLFramework/Actor.h>
#include <SDLFramework/BehaviorComponent.h>
#include <SDLFramework/EComponentId.h>
#include <SDLFramework/InputSystem.h>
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

            //! パドルのステートマシン
            class PaddleStateMachine
            {
            public:
                //! ステート
                enum class EStateId : BehaviorComponent::StateId
                {
                    Idle,     //! 待機
                    MoveUp,   //! 上に移動
                    MoveDown, //! 下に移動

                    End
                };

            public:
                //! Idle の更新処理
                BehaviorComponent::StateId stateIdleUpdateFunc(Actor* p_actor, f32 delta_time)
                {
                    EStateId next_state = EStateId::Idle;
                    V2f      pos        = getTransform_(p_actor)->getPos();

                    if ( InputSystem::Get()->isPressed(EKeyCode::Up) || InputSystem::Get()->isHold(EKeyCode::Up) )
                    {
                        pos.y      += cMoveSpeed * delta_time;
                        next_state =  EStateId::MoveUp;
                    }
                    else if ( InputSystem::Get()->isPressed(EKeyCode::Down) || InputSystem::Get()->isHold(EKeyCode::Down) )
                    {
                        pos.y      -= cMoveSpeed * delta_time;
                        next_state =  EStateId::MoveDown;
                    }

                    pos.y = clampPosY_(pos.y);
                    getTransform_(p_actor)->setPos(pos);

                    return static_cast<BehaviorComponent::StateId>(next_state);
                }

                //! MoveUp の更新処理
                BehaviorComponent::StateId stateMoveUpUpdateFunc(Actor* p_actor, f32 delta_time)
                {
                    EStateId next_state = EStateId::MoveUp;
                    V2f      pos = getTransform_(p_actor)->getPos();

                    if ( InputSystem::Get()->isPressed(EKeyCode::Up) || InputSystem::Get()->isHold(EKeyCode::Up) )
                    {
                        pos.y += cMoveSpeed * delta_time;
                    }
                    else if ( InputSystem::Get()->isPressed(EKeyCode::Down) )
                    {
                        pos.y -= cMoveSpeed * delta_time;
                        next_state = EStateId::MoveDown;
                    }
                    else
                    {
                        next_state = EStateId::Idle;
                    }

                    pos.y = clampPosY_(pos.y);
                    getTransform_(p_actor)->setPos(pos);

                    return static_cast<BehaviorComponent::StateId>(next_state);
                }

                //! MoveDown の更新処理
                BehaviorComponent::StateId stateMoveDownUpdateFunc(Actor* p_actor, f32 delta_time)
                {
                    EStateId next_state = EStateId::MoveDown;
                    V2f      pos = getTransform_(p_actor)->getPos();

                    if ( InputSystem::Get()->isPressed(EKeyCode::Down) || InputSystem::Get()->isHold(EKeyCode::Down) )
                    {
                        pos.y -= cMoveSpeed * delta_time;
                    }
                    else if ( InputSystem::Get()->isPressed(EKeyCode::Up) )
                    {
                        pos.y += cMoveSpeed * delta_time;
                        EStateId next_state = EStateId::MoveUp;
                    }
                    else
                    {
                        next_state = EStateId::Idle;
                    }

                    pos.y = clampPosY_(pos.y);
                    getTransform_(p_actor)->setPos(pos);

                    return static_cast<BehaviorComponent::StateId>(next_state);
                }

            private:
                //! 移動スピード
                const f32 cMoveSpeed = 300.f;

            private:
                //! トランスフォームコンポーネントを取得
                TransformComponent* getTransform_(Actor* p_actor) const noexcept
                {
                    auto* p_transform = p_actor->getComponent<TransformComponent>(EComponentId::Transform);
                    return p_transform;
                }

                f32 clampPosY_(f32 pos_y) const noexcept
                {
                    // NOTE() 見やすいように少しだけ隙間を開ける
                    return std::min(std::max(pos_y, cMinPosY + 15.f + 1.f + 37.5f), cMaxPosY - 15.f - 1.f - 37.5f);
                }
            };

            auto paddle_state_machine = PaddleStateMachine{};
            auto paddle_wall          = std::make_unique<Actor>();
            {
                paddle_wall->addComponent<RendererComponent>(EComponentId::Renderer);
                paddle_wall->addComponent<TransformComponent>(EComponentId::Transform);
                paddle_wall->addComponent<BehaviorComponent>(EComponentId::Behavior);

                auto* p_transform = paddle_wall->getComponent<TransformComponent>(EComponentId::Transform);
                p_transform->setPos({.x = cMinPosX + 5.f, .y = 0.f});
                p_transform->setScale({.x = 2.f, .y = 15.f});

                auto* p_behavior = paddle_wall->getComponent<BehaviorComponent>(EComponentId::Behavior);
                p_behavior->bindUpdateFunc(static_cast<BehaviorComponent::StateId>(PaddleStateMachine::EStateId::Idle),
                                           &paddle_state_machine,
                                           &PaddleStateMachine::stateIdleUpdateFunc);
                p_behavior->bindUpdateFunc(static_cast<BehaviorComponent::StateId>(PaddleStateMachine::EStateId::MoveUp),
                                           &paddle_state_machine,
                                           &PaddleStateMachine::stateMoveUpUpdateFunc);
                p_behavior->bindUpdateFunc(static_cast<BehaviorComponent::StateId>(PaddleStateMachine::EStateId::MoveDown),
                                           &paddle_state_machine,
                                           &PaddleStateMachine::stateMoveDownUpdateFunc);
            }

            p_framework->runLoop();
        }

        p_framework->shutdown();
    }
    
    return 0;
}
//------------------------------------------------------------------------------
