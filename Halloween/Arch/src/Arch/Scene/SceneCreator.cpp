//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーン生成クラス
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "Scene/SceneCreator.h"

//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
SceneCreator::Product SceneCreator::create(const SceneID id) const
{
    if ( !mCreateFuncTable[id] )
    {
        // 生成関数が呼び出し不可能だった
        return nullptr;
    }

    auto scene = mCreateFuncTable[id]();
    {
        // NOTE() 必要に応じて、シーンの初期化処理などを呼ぶ
    }
    return scene;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
bool SceneCreator::registerCreateFunc(const SceneID id, CreateFunction create_func) noexcept
{
    // 既に生成関数が登録されていないかチェック
    assert(!mCreateFuncTable[id]);

    // 指定 ID のシーン生成関数を設定
    mCreateFuncTable[id] = create_func;

    // 生成関数が呼び出し可能かチェック
    const bool is_success = static_cast<bool>(mCreateFuncTable[id]);
    return is_success;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
SceneCreator::SceneCreator(std::size_t max_scene_num)
    : mCreateFuncTable(max_scene_num)
{
}
//------------------------------------------------------------------------------
}  //  namespace halloween::system
//------------------------------------------------------------------------------