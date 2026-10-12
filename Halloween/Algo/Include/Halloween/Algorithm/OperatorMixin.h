//------------------------------------------------------------------------------
//! @file
//! @brief     逆ポーランド記法で使用するオペレーターの Mixin です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Algorithm/Token.h"
#include "Halloween/Core/MacroDefine.h"

// std
#include <concepts>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  @brief オペレーターを扱うトークンの Mixin です。
 * 
 *  @tparam T       オペレーターの値型です。
 *  @tparam Derived 継承先のクラスです。
 */
template<typename T, class Derived>
class Token<T, false, Derived>
{
    /*!
     *  @brief 自身の型です。
     */
    using Self = Token<T, false, Derived>;

public:
    /*!
     *  @brief 加算演算子か取得します。
     *
     *  @retval true  加算演算子です。
     *  @retval false 加算演算子ではないです。
     */
    ALGO_NODISCARD constexpr bool isAddition() const noexcept
    {
        return derived_().isPlus();
    }

    /*!
     *  @brief 減算演算子か取得します。
     *
     *  @retval true  減算演算子です。
     *  @retval false 減算演算子ではないです。
     */
    ALGO_NODISCARD constexpr bool isSubtraction() const noexcept
    {
        return derived_().isMinus();
    }

    /*!
     *  @brief 乗算演算子か取得します。
     *
     *  @retval true  乗算演算子です。
     *  @retval false 乗算演算子ではないです。
     */
    ALGO_NODISCARD constexpr bool isMultiplication() const noexcept
    {
        return derived_().isMultipliedBy();
    }

    /*!
     *  @brief 除算演算子か取得します。
     *
     *  @retval true  除算演算子です。
     *  @retval false 除算演算子ではないです。
     */
    ALGO_NODISCARD constexpr bool isDivision() const noexcept
    {
        return derived_().isDividedBy();
    }

protected:
    /*!
     *  @brief コンストラクタです。
     */
    constexpr Token() noexcept = default;

    /*!
     *  @brief デストラクタです。
     */
    ~Token() = default;

private:
    /*!
     *  @brief  派生クラスへの const 参照を取得します。
     *
     *  @return 派生クラスへの const 参照を返します。
     */
    constexpr const Derived& derived_() const noexcept
    {
        static_assert(Operator<Derived>, "Derived does not satisfy the Operator concept.");
        static_assert(std::derived_from<Derived, Self>, "Derived must derive from Token.");

        return static_cast<const Derived&>(*this);
    }
};
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------