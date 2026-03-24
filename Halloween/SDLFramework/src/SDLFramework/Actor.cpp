//------------------------------------------------------------------------------
/*! @file
 *  @brief      アクター
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/Actor.h"

// framework
#include "SDLFramework/ActorSystem.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
Actor::Actor()
{
    ActorSystem::Get()->registerActor(this, Passkey<Actor>{});
}
//------------------------------------------------------------------------------
Actor::~Actor() noexcept
{
    ActorSystem::Get()->unregisterActor(this, Passkey<Actor>{});
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void Actor::update()
{
    for ( EComponentId comp_id = EComponentId::Start; comp_id < EComponentId::End; ++comp_id )
    {
        if ( mCompTable.contains(comp_id) )
        {
            mCompTable.at(comp_id)->update();
        }
    }
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
IComponent* Actor::getComponent(EComponentId comp_id) const noexcept
{
    if ( const bool has_comp = mCompTable.contains(comp_id); !has_comp )
    {
        return nullptr;
    }

    IComponent* p_comp = mCompTable.at(comp_id).get();
    return p_comp;
}
//------------------------------------------------------------------------------
/*!
 *  追加 / 削除
 */
//------------------------------------------------------------------------------
bool Actor::removeComponent(EComponentId comp_id) noexcept
{
    const bool result = mCompTable.erase(comp_id) > 0;
    return result;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------