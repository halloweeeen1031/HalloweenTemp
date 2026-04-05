//------------------------------------------------------------------------------
/*! @file
 *  @brief      2D 移動システム - ECS
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "ECS/Component/Position.h"
#include "ECS/Component/Velocity.h"
#include "ECS/ComponentDefine.h"
#include "ECS/Entity.h"

// std
#include <vector>
//------------------------------------------------------------------------------
namespace halloween::ecs {
//------------------------------------------------------------------------------
template <Component T>
class ComponentMgr;
//------------------------------------------------------------------------------
class Move2DSys final
{
public:
    //! 位置コンポーネント管理
    using PositionComponentMgr = ComponentMgr<Position2D<float>>;

    //! 速度コンポーネント管理
    using VelocityComponentMgr = ComponentMgr<Velocity2D<float>>;

public:
    /*!
     *  @brief      コンストラクタです。
     *  @param[out] p_pos_comp_mgr 位置コンポーネント管理
     *  @param[in]  p_vel_comp_mgr 速度コンポーネント管理
     */
    Move2DSys(PositionComponentMgr* p_pos_comp_mgr, const VelocityComponentMgr* p_vel_comp_mgr);

public:
    /*!
     *  @brief     2D 移動システムの更新を行います。
     *  @param[in] entities   エンティティリスト
     *  @param[in] delta_time 経過時間
     */
    void update(const std::vector<Entity>& entities,  float delta_time) noexcept;

private:
    PositionComponentMgr*       mpPosCompMgr{nullptr}; //! 位置コンポーネント管理
    const VelocityComponentMgr* mpVelCompMgr{nullptr}; //! 速度コンポーネント管理
};
//------------------------------------------------------------------------------
} // namespace halloween::ecs
//------------------------------------------------------------------------------