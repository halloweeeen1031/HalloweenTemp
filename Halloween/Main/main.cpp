//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// arch
#include "ECS/ComponentMgr.h"
#include "ECS/EntityMgr.h"

struct Vector3
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    halloween::ecs::EntityMgr entity_mgr{};
    const auto entity1 = entity_mgr.createEntity();
    const auto entity2 = entity_mgr.createEntity();
    const auto entity3 = entity_mgr.createEntity();

    halloween::ecs::ComponentMgr<Vector3> cmp_mgr{};

    bool is_result = cmp_mgr.addComponent(entity1, 1.f, 2.f, 3.f);
    {
        is_result = cmp_mgr.addComponent(entity1, 4.f, 5.f, 6.f);
        is_result = cmp_mgr.hasComponent(entity1);
        is_result = cmp_mgr.removeComponent(entity1);
        is_result = cmp_mgr.hasComponent(entity1);
    }
    auto* p_vec = cmp_mgr.findComponent(entity1);
    {
        is_result = cmp_mgr.addComponent(entity1, 4.f, 5.f, 6.f);
        p_vec = cmp_mgr.findComponent(entity1);
    }
    return std::cin.get();
}
//------------------------------------------------------------------------------