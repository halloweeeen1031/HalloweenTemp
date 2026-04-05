//------------------------------------------------------------------------------
/*! @file
 *  @brief      2D 移動システム - ECS
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "ECS/Move2DSys.h"

// arch
#include "ECS/ComponentMgr.h"

// std
#include <cassert>
//------------------------------------------------------------------------------
namespace halloween::ecs {
//------------------------------------------------------------------------------
/*!
 *  実装
 */
//------------------------------------------------------------------------------
Move2DSys::Move2DSys(PositionComponentMgr* p_pos_comp_mgr, const VelocityComponentMgr* p_vel_comp_mgr)
    : mpPosCompMgr{p_pos_comp_mgr}
    , mpVelCompMgr{p_vel_comp_mgr}
{
}
//------------------------------------------------------------------------------
void Move2DSys::update(const std::vector<Entity>& entities, float delta_time) noexcept
{
    assert((mpPosCompMgr != nullptr) && "Position component manager is nullptr.");
    assert((mpVelCompMgr != nullptr) && "Velocity component manager is nullptr.");

    for ( auto&& entity : entities )
    {
        auto* p_pos = mpPosCompMgr->findComponent(entity);
        if ( !p_pos )
        {
            continue;
        }

        auto* p_vel = mpVelCompMgr->findComponent(entity);
        if ( !p_vel )
        {
            continue;
        }

        p_pos->x += p_vel->x * delta_time;
        p_pos->y += p_vel->y * delta_time;
    }
}
//------------------------------------------------------------------------------
} // namespace halloween::ecs
//------------------------------------------------------------------------------