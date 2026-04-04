//------------------------------------------------------------------------------
/*! @file
 *  @brief      コンポーネント管理 - ECS
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// ecs
#include "ECS/ComponentMgr.h"

// std
#include <utility>
//------------------------------------------------------------------------------
namespace halloween::ecs {
//------------------------------------------------------------------------------
/*!
 *  取得
 */
//------------------------------------------------------------------------------
template <Component T>
bool ComponentMgr<T>::hasComponent(const Entity entity) const noexcept
{
    const bool has_cmp = mCmpTable.contains(entity);
    return has_cmp;
}
//------------------------------------------------------------------------------
template <Component T>
T* ComponentMgr<T>::findComponent(const Entity entity) noexcept
{
    if (!hasComponent(entity))
    {
        // コンポーネントを持っていない
        return nullptr;
    }

    return &(mCmpTable.at(entity));
}
//------------------------------------------------------------------------------
template <Component T>
const T* ComponentMgr<T>::findComponent(const Entity entity) const noexcept
{
    if (!hasComponent(entity))
    {
        // コンポーネントを持っていない
        return nullptr;
    }

    return &(mCmpTable.at(entity));
}
//------------------------------------------------------------------------------
/*!
 *  設定
 */
//------------------------------------------------------------------------------
template <Component T>
template<typename... Args>
bool ComponentMgr<T>::addComponent(const Entity entity, Args&&... args) noexcept
{
    if (hasComponent(entity))
    {
        // 既にコンポーネントを持っているため
        return false;
    }

    // コンポーネントを追加
    auto [_, result] = mCmpTable.emplace(entity, T{std::forward<Args>(args)...});
    return result;
}
//------------------------------------------------------------------------------
template <Component T>
bool ComponentMgr<T>::removeComponent(const Entity entity) noexcept
{
    if (!hasComponent(entity))
    {
        // コンポーネントを持っていない
        return false;
    }

    const auto is_removed = mCmpTable.erase(entity) > 0;
    return is_removed;
}
//------------------------------------------------------------------------------
} // namespace halloween::ecs
//------------------------------------------------------------------------------