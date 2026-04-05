//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// arch
#include "ECS/Component/Position.h"
#include "ECS/Component/Velocity.h"
#include "ECS/ComponentMgr.h"
#include "ECS/EntityMgr.h"
#include "ECS/Move2DSys.h"

//------------------------------------------------------------------------------
namespace halloween::ecs {
//------------------------------------------------------------------------------
using Position2DfComponentMgr = ComponentMgr<Position2D<float>>;
using Velocity2DfComponentMgr = ComponentMgr<Velocity2D<float>>;
//------------------------------------------------------------------------------
} // namespace halloween::ecs
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    using namespace halloween::ecs;

    std::vector<Entity> entities{};
    EntityMgr           entity_mgr{};

    // エンティティを生成
    auto entity = entity_mgr.createEntity();
    {
        entities.push_back(entity);
    }

    Position2DfComponentMgr pos_comp_mgr{};
    
    // 位置コンポーネントを追加
    {
        pos_comp_mgr.addComponent(entity, 0.0f, 0.0f);
    }

    Velocity2DfComponentMgr vel_comp_mgr{};

    // 速度コンポーネントを追加
    {
        vel_comp_mgr.addComponent(entity, 1.0f, 1.0f);
    }

    // 2D 移動システムを生成
    Move2DSys move_sys{&pos_comp_mgr, &vel_comp_mgr};
    {
        // 2D 移動システムを更新
        move_sys.update(entities, 1.0f / 60.f);
    }

    return std::cin.get();
}
//------------------------------------------------------------------------------