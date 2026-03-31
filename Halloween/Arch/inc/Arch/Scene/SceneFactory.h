//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーンのファクトリクラス
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Scene/SceneID.h"

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class IScene;
class SceneFactoryRegistry;
//------------------------------------------------------------------------------
/*!
 *  @brief シーンのファクトリクラスです。
 */
class SceneFactory final
{
public:
    /*!
     *  @brief 生成するシーンの型です。
     */
    using Product = std::unique_ptr<IScene>;

public:
     /*!
     *  @brief     コンストラクタです。
     *  @param[in] p_registry シーン生成クラスのレジストリ
     */
    explicit SceneFactory(const SceneFactoryRegistry* p_registry);

public:
    /*!
     *  @brief     シーンを生成します。
     *  @param[in] id 生成するシーンの ID
     *  @return    生成した指定 ID のシーンを返します。
     */
    Product create(const SceneID id) const;

private:
    const SceneFactoryRegistry* mpRegistry{nullptr}; //! シーン生成クラスのレジストリ
};
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------