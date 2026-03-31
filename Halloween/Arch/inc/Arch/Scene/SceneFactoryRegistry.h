//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーン生成クラスのレジストリ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Scene/ISceneCreator.h"
#include "Scene/SceneID.h"

// std
#include <concepts>
#include <memory>
#include <unordered_map>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!
 *  シーン生成クラスのレジストリです。
 */
//------------------------------------------------------------------------------
class SceneFactoryRegistry final
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit SceneFactoryRegistry();

public:
    /*!
     *  @brief シーン生成クラスを取得します。
     *  @param[in] id 生成するシーンの ID
     *  @return    指定 ID のシーン生成クラスを返します。
     *             指定 ID が登録されていない場合は nullptr を返します。
     */
    const ISceneCreator* get(SceneID id) const noexcept;

public:
    /*!
     *  @brief     シーン生成クラスを登録します。
     *  @param[in] id   生成するシーンの ID
     *  @param[in] args 登録するシーン生成クラスのコンストラクタに渡す引数
     *  @return    登録に成功した場合は true を返します。
     */
    template<std::derived_from<ISceneCreator> T, typename... Args>
    bool registerCreator(const SceneID id, Args&&... args) noexcept;

private:
    /*!
     *  @brief シーン生成クラスのテーブルです。
     */
    using CreatorTable = std::unordered_map<SceneID, std::unique_ptr<ISceneCreator>>;

private:
    /*!
     *  @brief     シーン生成クラスを登録します。
     *  @param[in] id      生成するシーンの ID
     *  @param[in] creator 登録するシーン生成クラス
     *  @return    登録に成功した場合は true を返します。
     */
    bool registerCreator_(const SceneID id, std::unique_ptr<ISceneCreator>&& creator) noexcept;

private:
    CreatorTable mCreatorTable; //! シーン生成クラステーブル
};
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------
#include "Scene/SceneFactoryRegistry.hpp"
//------------------------------------------------------------------------------