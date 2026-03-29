//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーンのファクトリクラス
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
#include <memory>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class SceneSystem;
//------------------------------------------------------------------------------
/*!
 *  @brief シーンのファクトリクラスです。
 */
class SceneFactory final
{
    //! システム側でしか構築できないようにする
    friend SceneSystem;

public:
    /*!
     *  @brief シーン生成クラスです。
     */
    using Creator = creational::ICreator<std::unique_ptr<IScene>>;

    /*!
     *  @brief 生成するシーンの型です。
     */
    using Product = Creator::Product;

public:
    /*!
     *  @brief     シーンを生成します。
     *  @param[in] id 生成するシーンの ID
     *  @return    指定 ID のシーンを返します。
     */
    Product create(const SceneID id) const;

public:
     /*!
     *  @brief コンストラクタです。
     */
    explicit SceneFactory();
};
//------------------------------------------------------------------------------
}  //  namespace halloween::system
//------------------------------------------------------------------------------