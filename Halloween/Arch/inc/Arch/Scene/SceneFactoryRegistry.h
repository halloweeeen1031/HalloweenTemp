//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーン生成クラスのレジストリ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Scene/SceneID.h"

// std
#include <memory>
#include <type_traits>
#include <unordered_map>
//------------------------------------------------------------------------------
namespace halloween::creational {
//------------------------------------------------------------------------------
template<class T>
class ICreator;
//------------------------------------------------------------------------------
}  //  namespace halloween::creational
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class IScene;
class SceneSystem;
//------------------------------------------------------------------------------
/*!
 *  シーン生成クラスのレジストリです。
 */
//------------------------------------------------------------------------------
class SceneFactoryRegistry final
{
    //! システム側でしか構築できないようにする
    friend SceneSystem;

public:
    /*!
     *  @brief シーン生成クラスです。
     */
    using Creator = creational::ICreator<std::unique_ptr<IScene>>;

public:
    /*!
     *  @brief シーン生成クラスを取得します。
     *  @param[in] id 生成するシーンの ID
     *  @return    指定 ID のシーン生成クラスを返します。
     *             指定 ID のシーン生成クラスが存在しない場合は nullptr を返します。
     */
    const Creator* get(SceneID id) const noexcept;

public:
    /*!
     *  @brief     シーン生成クラスを登録します。
     *  @param[in] id   生成するシーンの ID
     *  @param[in] args 登録するシーン生成クラスのコンストラクタに渡す引数
     *  @return    登録に成功した場合は true を返します。
     */
    template<std::derived_from<Creator> T, typename... Args>
    bool registerCreator(const SceneID id, Args&&... args) noexcept;

private:
    /*!
     *  @brief シーン生成クラスのテーブルです。
     */
    using CreatorTable = std::unordered_map<SceneID, Creator>;

public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit SceneFactoryRegistry();

private:
    /*!
     *  @brief     シーン生成クラスを登録します。
     *  @param[in] id      生成するシーンの ID
     *  @param[in] creator 登録するシーン生成クラス
     *  @return    登録に成功した場合は true を返します。
     */
    bool registerCreator_(const SceneID id, std::unique_ptr<Creator>&& creator) noexcept;

private:
    CreatorTable mCreatorTable{}; //! シーン生成クラステーブル
};
//------------------------------------------------------------------------------
}  //  namespace halloween::system
//------------------------------------------------------------------------------
#include "SceneFactoryRegistry.hpp"
//------------------------------------------------------------------------------