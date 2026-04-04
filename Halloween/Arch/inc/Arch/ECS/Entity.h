//------------------------------------------------------------------------------
/*! @file
 *  @brief      エンティティ - ECS
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// std
#include <compare>
#include <cstdint>
//------------------------------------------------------------------------------
namespace halloween::ecs {
//------------------------------------------------------------------------------
struct Entity
{
public:
    /*!
     *  @brief エンティティ ID の型です。
     */
    using IDType = std::uint64_t;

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

    /*!
     *  @brief  エンティティ ID への変換演算子です。
     *  @return エンティティ ID を返します。
     */
    explicit constexpr operator IDType() const noexcept
    {
        return mId;
    }

private:
    const IDType mId{0}; //! エンティティ ID
};
//------------------------------------------------------------------------------
} // namespace halloween::ecs
//------------------------------------------------------------------------------