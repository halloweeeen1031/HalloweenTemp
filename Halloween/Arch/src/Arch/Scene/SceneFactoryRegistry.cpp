//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーン生成クラスのレジストリ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "Scene/SceneFactoryRegistry.h"

// arch
#include "GoF/ICreator.h"
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
SceneFactoryRegistry::SceneFactoryRegistry()
{
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
const SceneFactoryRegistry::Creator* SceneFactoryRegistry::get(SceneID id) const noexcept
{
    if ( auto itr = mCreatorTable.find(id); itr != mCreatorTable.end() )
    {
        return &(itr->second);
    }

    // 指定 ID のシーン生成クラスが存在しないため
    return nullptr;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
bool SceneFactoryRegistry::registerCreator_(const SceneID id, std::unique_ptr<Creator>&& creator) noexcept
{
    if ( mCreatorTable.contains(id) )
    {
        // 既に登録されている ID のため
        return false;
    }

    // シーン生成クラスを登録
    auto [_, result] = mCreatorTable.emplace(id, std::move(creator));
    return result;
}
//------------------------------------------------------------------------------
}  //  namespace halloween::system
//------------------------------------------------------------------------------