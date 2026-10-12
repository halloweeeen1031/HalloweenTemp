//------------------------------------------------------------------------------
//! @file
//! @brief     逆ポーランド記法で使用するオペランドの Mixin です。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Algorithm/Token.h"
#include "Halloween/Core/MacroDefine.h"

// std
#include <concepts>
#include <optional>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  @brief 継承先のメンバ関数が例外を送出する可能性があるかを指定するためのマクロです。
 * 
 *  @param[in] func_name 継承先のメンバ関数名です。
 * 
 *  メンバ関数の引数には必ず、引数 token が指定される前提です。
 */
#define ALGO_NOEXCEPT_DERIVED_FUNC(func_name) noexcept(noexcept(derived_().func_name(token)))
//------------------------------------------------------------------------------
/*!
 *  @brief オペランドを扱うトークンの Mixin です。
 */
template<typename T, class Derived>
class Token<T, true, Derived>
{
    /*!
     *  @brief 自身の型です。
     */
    using Self = Token<T, true, Derived>;

public:
    /*!
     *  @brief 計算結果の型です。
     */
    using Result = std::optional<Derived>;

public:
    /*!
     *  @brief `+` 演算子です。
     *
     *  @param[in] token 加算するオペランドです。
     *
     *  @return 加算結果を返します。
     *
     *  演算結果が有効な値の範囲外の場合は、nullopt を返します。
     */
    ALGO_NODISCARD constexpr Result operator+(const Derived& token) const ALGO_NOEXCEPT_DERIVED_FUNC(add)
    {
        return derived_().add(token);
    }

    /*!
     *  @brief `-` 演算子です。
     *
     *  @param[in] token 減算するオペランドです。
     *
     *  @return 減算結果を返します。
     *
     *  演算結果が有効な値の範囲外の場合は、nullopt を返します。
     */
    ALGO_NODISCARD constexpr Result operator-(const Derived& token) const ALGO_NOEXCEPT_DERIVED_FUNC(sub)
    {
        return derived_().sub(token);
    }

    /*!
     *  @brief `*` 演算子です。
     *
     *  @param[in] token 乗算するオペランドです。
     *
     *  @return 乗算結果を返します。
     *
     *  演算結果が有効な値の範囲外の場合は、nullopt を返します。
     */
    ALGO_NODISCARD constexpr Result operator*(const Derived& token) const ALGO_NOEXCEPT_DERIVED_FUNC(mul)
    {
        return derived_().mul(token);
    }

    /*!
     *  @brief `/` 演算子です。
     *
     *  @param[in] token 除算するオペランドです。
     *
     *  @return 除算結果を返します。
     *
     *  演算結果が有効な値の範囲外の場合は、nullopt を返します。
     *  ゼロ除算を行おうとした場合も同様です。
     */
    ALGO_NODISCARD constexpr Result operator/(const Derived& token) const ALGO_NOEXCEPT_DERIVED_FUNC(div)
    {
        return derived_().div(token);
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

protected:
    /*!
     *  @brief  派生クラスへの const 参照を取得します。
     * 
     *  @return 派生クラスへの const 参照を返します。
     */
    constexpr const Derived& derived_() const noexcept
    {
        static_assert(Operand<Derived>, "add, sub, mul and div functions are undefined.");
        static_assert(std::derived_from<Derived, Self>, "Derived must derive from Token.");

        return static_cast<const Derived&>(*this);
    }
};
//------------------------------------------------------------------------------
#undef ALGO_NOEXCEPT_DERIVED_FUNC
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------