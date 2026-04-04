//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// arch
#include "ECS/EntityMgr.h"

//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    halloween::ecs::EntityMgr entity_mgr{};
    {
        const auto entity1 = entity_mgr.createEntity();
        const auto entity2 = entity_mgr.createEntity();
        const auto entity3 = entity_mgr.createEntity();
    }

    return 0;
}
//------------------------------------------------------------------------------