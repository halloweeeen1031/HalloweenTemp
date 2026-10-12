//------------------------------------------------------------------------------
//! @file
//! @brief     逆ポーランド記法で使用する char 型トークンです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Algorithm/OperatorMixin.h"
#include "Halloween/Core/MacroDefine.h"

// std
#include <cassert>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  @brief char 型のオペレーターです。
 */
class OperatorChar final : public Token<char, false, OperatorChar>
{
    /*!
     *  @brief 継承元のクラスです。
     */
    using Super = Token<char, false, OperatorChar>;

public:
    /*!
     *  @brief トークンの値型です。
     */
    using ValueType = char;

public:
    /*!
     *  @brief コンストラクタです。
     *
     *  '+' 演算子として初期化されます。
     */
    ALGO_NODISCARD explicit constexpr OperatorChar() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in] value トークンの値です。
     */
    ALGO_NODISCARD explicit constexpr OperatorChar(const ValueType value) noexcept
        : Super()
        , mValue{value}
    {
        assert(isPlus() || isMinus() || isMultipliedBy() || isDividedBy());
    }

protected:
    /*!
     *  @brief '+' 演算子か取得します。
     *
     *  @retval true  '+' 演算子です。
     *  @retval false '+' 演算子ではないです。
     */
    ALGO_NODISCARD constexpr bool isPlus() const noexcept
    {
        return (mValue == '+');
    }

    /*!
     *  @brief '-' 演算子か取得します。
     *
     *  @retval true  '-' 演算子です。
     *  @retval false '-' 演算子ではないです。
     */
    ALGO_NODISCARD constexpr bool isMinus() const noexcept
    {
        return (mValue == '-');
    }

    /*!
     *  @brief '*' 演算子か取得します。
     *
     *  @retval true  '*' 演算子です。
     *  @retval false '*' 演算子ではないです。
     */
    ALGO_NODISCARD constexpr bool isMultipliedBy() const noexcept
    {
        return (mValue == '*');
    }

    /*!
     *  @brief '/' 演算子か取得します。
     *
     *  @retval true  '/' 演算子です。
     *  @retval false '/' 演算子ではないです。
     */
    ALGO_NODISCARD constexpr bool isDividedBy() const noexcept
    {
        return (mValue == '/');
    }

private:
    ValueType mValue = '+'; //! オペレーターの値です。
};
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------