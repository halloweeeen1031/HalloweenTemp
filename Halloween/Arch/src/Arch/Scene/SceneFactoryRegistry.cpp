//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーン生成クラスのレジストリ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "Scene/SceneFactoryRegistry.h"

//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
const ISceneCreator* SceneFactoryRegistry::get(SceneID id) const noexcept
{
    if ( auto itr = mCreatorTable.find(id); itr != mCreatorTable.end() )
    {
        return itr->second.get();
    }

    // 指定 ID のシーン生成クラスが存在しないため
    return nullptr;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
SceneFactoryRegistry::SceneFactoryRegistry()
    : mCreatorTable()
{
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
bool SceneFactoryRegistry::registerCreator_(const SceneID id, std::unique_ptr<ISceneCreator>&& creator) noexcept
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