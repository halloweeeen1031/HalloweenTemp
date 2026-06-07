//------------------------------------------------------------------------------
/*! @file
 *  @brief      ステータス値の共通機能
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Attribute.h"
#include "Core/Concept.h"
#include "Math/Math.h"
//------------------------------------------------------------------------------
namespace halloween::rpg {
//------------------------------------------------------------------------------
template<Arithmetics T, class Derived>
class AttributeMixin
{
    //! エイリアス
    using Self = AttributeMixin<T, Derived>;

public:
    //! 値の型
    using ValueType = T;

public:
    /*!
     *  @brief  現在の値を取得します。
     *  @return 現在の値を返します。
     */
    HW_NODISCARD constexpr T value() const noexcept;

public:
    /*!
     *  @brief     *= 演算子です。
     *  @param[in] mul 乗数
     *  @return    乗算された自身の参照を返します。
     */
    constexpr Derived& operator*=(T mul) noexcept;

    /*!
     *  @brief     * 演算子です。
     *  @param[in] mul 乗数
     *  @return    乗算された値を返します。
     */
    HW_NODISCARD constexpr Derived operator*(T mul) const noexcept;

    /*!
     *  @brief     /= 演算子です。
     *  @param[in] div 除数
     *  @return    除算された自身の参照を返します。
     */
    constexpr Derived& operator/=(T div) noexcept;

    /*!
     *  @brief     / 演算子です。
     *  @param[in] div 除数
     *  @return    除算された値を返します。
     */
    HW_NODISCARD constexpr Derived operator/(T div) const noexcept;

public:
    /*!
     *  @brief     三方比較演算子です。
     *  @param[in] other 比較対象
     *  @return    比較結果を返します。
     */
    HW_NODISCARD constexpr auto operator<=>(const Self& other) const noexcept = default;

protected:
    /*!
     *  @brief コンストラクタです。
     *  @param[in] val 初期値
     */
    explicit constexpr AttributeMixin(T val);

    /*!
     *  @brief デストラクタです。
     */
    ~AttributeMixin() = default;

    /*!
     *  @brief  現在の値へのポインタを取得します。
     *  @return 現在の値へのポインタを返します。
     */
    HW_NODISCARD constexpr T* valuePtr_() noexcept;

protected:
    /*!
     *  @brief  派生クラスへの参照を取得します。
     *  @return 派生クラスへの参照を返します。
     */
    constexpr Derived& derived_() noexcept;

    /*!
     *  @brief  派生クラスへの参照を取得します。
     *  @return 派生クラスへの参照を返します。
     */
    constexpr const Derived& derived_() const noexcept;

private:
    //! 算術演算
    using Math = math::Math<T>;

private:
    T mValue{Math::cZero}; //! ステータス値
};
//------------------------------------------------------------------------------
} // namespace halloween::rpg
//------------------------------------------------------------------------------
#include "RPG/ValueObject/AttributeMixin.hpp"