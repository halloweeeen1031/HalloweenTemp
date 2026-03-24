//------------------------------------------------------------------------------
/*! @file
 *  @brief      アクターシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
 //------------------------------------------------------------------------------
#include "SDLFramework/ActorSystem.h"

// framework
#include "SDLFramework/Actor.h"

// std
#include <algorithm>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
ActorSystem::ActorSystem()
{
}
//------------------------------------------------------------------------------
ActorSystem::~ActorSystem()
{
}
//------------------------------------------------------------------------------
/*!
 *  初期化 / 終了
 */
//------------------------------------------------------------------------------
bool ActorSystem::initialize()
{
    // 登録するアクターの空きを確保
    mpActors.clear();

    return true;
}
//------------------------------------------------------------------------------
void ActorSystem::finalize()
{
    mpActors.clear();
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void ActorSystem::update()
{
    for ( auto* p_actor : mpActors )
    {
        p_actor->update();
    }
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
bool ActorSystem::registerActor(Actor* p_actor, Passkey<Actor>) noexcept
{
    FW_LOG_ERROR_UNLESS(p_actor, "Actor to be registered is nullptr.");

    if ( isActorFull_() || hasActor_(p_actor) )
    {
        FW_LOG_ERROR_UNLESS(!isActorFull_(), "Registered actors are full.");
        FW_LOG_ERROR_UNLESS(!hasActor_(p_actor), "Actor is already registered.");
        return false;
    }

    // 生成したアクターを登録
    mpActors.push_back(p_actor);

    return true;
}
//------------------------------------------------------------------------------
void ActorSystem::unregisterActor(Actor* p_actor, Passkey<Actor>) noexcept
{
    FW_LOG_ERROR_UNLESS(p_actor, "Actor to be unregistered is nullptr.");

    if ( !hasActor_(p_actor) )
    {
        FW_LOG_DEBUG("Actor is not registered.");
        return;
    }

    // 登録済みのアクターを削除
    mpActors.remove(p_actor);
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
bool ActorSystem::isActorFull_() const noexcept
{
    const auto registered_cnt = mpActors.size(); // 現在のアクター数
    const bool is_full        = registered_cnt >= cMaxActorNum;
    return is_full;
}
//------------------------------------------------------------------------------
bool ActorSystem::hasActor_(const Actor* p_actor) const noexcept
{
    const bool has_actor = std::ranges::find(mpActors, p_actor) != mpActors.end();
    return has_actor;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------