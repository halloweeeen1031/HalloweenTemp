//------------------------------------------------------------------------------
/*! @file
 *  @brief      HP 値オブジェクト
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Alias.h"
#include "RPG/ValueObject/Damage.h"
#include "RPG/ValueObject/RangeAttributeMixin.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<Arithmetics T>
class HitPoint final : public RangeAttributeMixin<T, HitPoint<T>>
{
    //! エイリアス
    using Super = RangeAttributeMixin<T, HitPoint<T>>;
    using Self  = HitPoint<T>;

public:
    /*!
     *  @brief     コンストラクタです。
     *  @param[in] max_hp 最大 HP
     */
    explicit constexpr HitPoint(T max_hp)
        : Super(max_hp)
    {
    }

public:
    /*!
     *  @brief     ダメージを適用します。
     *  @param[in] damage ダメージ
     *  @return    ダメージを適用した自身の参照を返します。
     */
    constexpr HitPoint& apply(const Damage<T>& damage) noexcept;

public:
    /*!
     *  @brief     -= 演算子です。
     *  @param[in] damage ダメージ
     *  @return    ダメージを適用した自身の参照を返します。
     */
    constexpr Self& operator-=(const Damage<T>& damage) noexcept;

    /*!
     *  @brief     - 演算子です。
     *  @param[in] damage ダメージ
     *  @return    ダメージを適用した HP を返します。
     */
    HW_NODISCARD constexpr Self operator-(const Damage<T>& damage) const noexcept;
};
//------------------------------------------------------------------------------
/*!
 *  エイリアス
 */
//------------------------------------------------------------------------------
using HPS8  = HitPoint<s8>;
using HPS16 = HitPoint<s16>;
using HPS32 = HitPoint<s32>;
using HPS64 = HitPoint<s64>;
using HPU8  = HitPoint<u8>;
using HPU16 = HitPoint<u16>;
using HPU32 = HitPoint<u32>;
using HPU64 = HitPoint<u64>;
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------
#include "RPG/ValueObject/HitPoint.hpp"