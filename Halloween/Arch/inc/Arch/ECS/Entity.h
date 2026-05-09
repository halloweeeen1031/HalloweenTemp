//------------------------------------------------------------------------------
/*! @file
 *  @brief      エンティティ - ECS
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Alias.h"

// std
#include <compare>
#include <functional>
//------------------------------------------------------------------------------
namespace halloween::ecs {
//------------------------------------------------------------------------------
struct Entity
{
    friend struct ::std::hash<Entity>;

public:
    /*!
     *  @brief エンティティ ID の型です。
     */
    using IDType = u64;

public:
    /*!
     *  @brief     コンストラクタです。
     *  @param[in] id エンティティ ID
     */
    explicit constexpr Entity(IDType id)
        : mId(id)
    {
    }

public:
    /*!
     *  @brief     三方比較演算子です。
     *  @param[in] other 比較対象のエンティティ
     *  @return    自身に対する比較対象との関係を返します。
     */
    auto operator<=>(const Entity& other) const = default;

private:
    const IDType mId{0}; //! エンティティ ID
};
//------------------------------------------------------------------------------
} // namespace halloween::ecs
//------------------------------------------------------------------------------
namespace std {
//------------------------------------------------------------------------------
/*!
 *  @brief エンティティのハッシュ関数です。
 */
template<>
struct hash<halloween::ecs::Entity>
{
public:
    /*!
     *  @brief     エンティティのハッシュ値を計算します。
     *  @param[in] entity ハッシュ値を計算するエンティティ
     *  @return    エンティティのハッシュ値を返します。
     */
    std::size_t operator()(const halloween::ecs::Entity& entity) const noexcept
    {
        return EntityIdHash{}(entity.mId);
    }

private:
    /*!
     *  @brief エンティティ ID のハッシュ関数です。
     */
    using EntityIdHash = std::hash<halloween::ecs::Entity::IDType>;
};
//------------------------------------------------------------------------------
} // namespace std
//------------------------------------------------------------------------------