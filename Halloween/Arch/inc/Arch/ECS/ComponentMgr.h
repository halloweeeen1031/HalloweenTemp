//------------------------------------------------------------------------------
/*! @file
 *  @brief      コンポーネント管理 - ECS
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// ecs
#include "ECS/ComponentDefine.h"
#include "ECS/Entity.h"

// std
#include  <unordered_map>
//------------------------------------------------------------------------------
namespace halloween::ecs {
//------------------------------------------------------------------------------
/*!
 *  @brief コンポーネント管理クラスです。
 *  @tparam T コンポーネントの型
 */
template <Component T>
class ComponentMgr final
{
public:
    /*!
     *  @brief     エンティティがコンポーネントを持っているか取得します。
     *  @param[in] entity 確認するエンティティ
     *  @return    エンティティがコンポーネントを持っている場合は true を返します。
     */
    bool hasComponent(const Entity entity) const noexcept;

    /*!
     *  @brief     コンポーネントを探します。
     *  @param[in] entity コンポーネントを探すエンティティ
     *  @return    コンポーネントが見つかった場合はそのポインタを返します。
     *             見つからなかった場合は nullptr を返します。
     */
    T* findComponent(const Entity entity) noexcept;

    /*!
     *  @brief     コンポーネントを探します。 const 版
     *  @param[in] entity コンポーネントを探すエンティティ
     *  @return    コンポーネントが見つかった場合はそのポインタを返します。
     *             見つからなかった場合は nullptr を返します。
     */
    const T* findComponent(const Entity entity) const noexcept;

public:
    /*!
     *  @brief     コンポーネントを追加します。
     *  @tparam    Args コンポーネントのコンストラクタに渡す引数の型
     *  @param[in] entity コンポーネントを追加するエンティティ
     *  @param[in] args コンポーネントのコンストラクタに渡す引数
     *  @return    新規でコンポーネントを追加した場合は true を返します。
     */
    template<typename... Args>
    bool addComponent(const Entity entity, Args&&... args) noexcept;

    /*!
     *  @brief     コンポーネントを削除します。
     *  @param[in] entity コンポーネントを削除するエンティティ
     *  @return    コンポーネントを削除した場合は true を返します。
     */
    bool removeComponent(const Entity entity) noexcept;

private:
    /*!
     *  @brief コンポーネントテーブルです。
     */
    using ComponentTable = std::unordered_map<Entity, T>;

private:
    ComponentTable mCmpTable{}; //! コンポーネントテーブル
};
//------------------------------------------------------------------------------
} // namespace halloween::ecs
//------------------------------------------------------------------------------
#include "ECS/ComponentMgr.hpp"
//------------------------------------------------------------------------------