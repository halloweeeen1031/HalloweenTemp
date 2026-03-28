//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーン生成クラス
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "GoF/ICreator.h"
#include "Scene/IScene.h"
#include "Scene/SceneID.h"

// std
#include <functional>
#include <vector>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class SceneSystem;
//------------------------------------------------------------------------------
/*!
 *  @brief シーンの生成クラスです。
 *  @note  シーン ID は 0 ~ 連番である前提です。
 */
class SceneCreator final : public creational::ICreator<SceneID, IScene>
{
    //! システム側でしか使用できないようにする
    friend SceneSystem;

    //! エイリアス
    using Super = creational::ICreator<SceneID, IScene>;
    using Self = SceneCreator;

public:
    /*!
     *  @brief シーンの生成関数です。
     */
    using CreateFunction = std::function<Product()>;

public:
    /*!
     *  @brief デストラクタです。
     */
    virtual ~SceneCreator() noexcept = default;

public:
    /*!
     *  @brief     シーンを生成します。
     *  @param[in] id 生成するシーンの ID
     *  @return    指定 ID のシーンを返します。
     */
    virtual Product create(const SceneID id) const override;

public:
    /*!
     *  @brief     シーンの生成関数を登録します。
     *  @param[in] id          生成するシーンの ID
     *  @param[in] create_func シーンの生成関数
     *  @return    生成関数の登録が成功した場合は true を返します。
     */
    bool registerCreateFunc(const SceneID id, CreateFunction create_func) noexcept;

private:
    /*!
     *  @brief シーンの生成関数テーブルです。
     */
    using CreateFunctionTable = std::vector<CreateFunction>;

private:
public:
     /*!
     *  @brief     コンストラクタです。
     *  @param[in] 生成するシーンの最大数
     */
    explicit SceneCreator(std::size_t max_scene_num);

private:
    CreateFunctionTable mCreateFuncTable; //! シーン生成関数テーブル
};
//------------------------------------------------------------------------------
}  //  namespace halloween::system
//------------------------------------------------------------------------------