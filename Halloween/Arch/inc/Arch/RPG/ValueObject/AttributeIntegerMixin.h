//------------------------------------------------------------------------------
/*! @file
 *  @brief      整数値ステータス値の共通機能
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Math/Math.h"
#include "RPG/ValueObject/AttributeMixin.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<std::integral T, class Derived>
class AttributeIntegerMixin : public AttributeMixin<T, Derived>
{
    //! エイリアス
    using Super = AttributeMixin<T, Derived>;
    using Self  = AttributeIntegerMixin<T, Derived>;

    //! 基底クラスのコンストラクタを使用可能にする
    using Super::Super;

public:
    //! 基底クラスの演算子を使用可能にする
    using Super::operator*=;
    using Super::operator*;
    using Super::operator/=;
    using Super::operator/;

public:
    /*!
     *  @brief     *= 演算子です。
     *  @param[in] mul 乗数
     *  @return    乗算された自身の参照を返します。
     */
    template<std::floating_point U>
    constexpr Derived& operator*=(U mul) noexcept;

    /*!
     *  @brief     * 演算子です。
     *  @param[in] mul 乗数
     *  @return    乗算された値を返します。
     */
    template<std::floating_point U>
    HW_NODISCARD constexpr Derived operator*(U mul) const noexcept;

    /*!
     *  @brief     /= 演算子です。
     *  @param[in] div 除数
     *  @return    除算された自身の参照を返します。
     */
    template<std::floating_point U>
    constexpr Derived& operator/=(U div) noexcept;

    /*!
     *  @brief     / 演算子です。
     *  @param[in] div 除数
     *  @return    除算された値を返します。
     */
    template<std::floating_point U>
    HW_NODISCARD constexpr Derived operator/(U div) const noexcept;

private:
    /*!
     *  @brief      飽和キャストを行います。
     *  @tparam[in] From キャスト元の型
     *  @param[in]  from キャスト元の値
     *  @return     キャストされた値を返します。
     */
    template<std::floating_point From>
    static constexpr T saturateCast_(From from) noexcept;
};
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------
#include "RPG/ValueObject/AttributeIntegerMixin.hpp"