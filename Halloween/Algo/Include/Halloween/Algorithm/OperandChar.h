//------------------------------------------------------------------------------
//! @file
//! @brief     逆ポーランド記法で使用する char 型トークンです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Algorithm/OperandMixin.h"
#include "Halloween/Core/MacroDefine.h"

// std
#include <cstdint>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  @brief char 型のオペランドです。
 * 
 *  数字文字 '0'～'9' を数値 0～9 として扱います。
 */
class OperandChar final : public Token<char, true, OperandChar>
{
    /*!
     *  @brief 継承元のクラスです。
     */
    using Super = Token<char, true, OperandChar>;

    /*!
     *  @brief 自身の型です。
     */
    using Self = OperandChar;

public:
    /*!
     *  @brief トークンの値型です。
     */
    using ValueType = char;

public:
    /*!
     *  @brief トークンが有効な値の範囲内か取得
     * 
     *  @param[in] token トークンです。
     * 
     *  @retval true  '0'～'9' の範囲内です。
     *  @retval false 範囲外です。
     */
    ALGO_NODISCARD static constexpr bool InRange(ValueType token) noexcept;

public:
    /*!
     *  @brief コンストラクタです。
     *
     *  最小値で初期化されます。
     */
    ALGO_NODISCARD explicit constexpr OperandChar() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     *
     *  @param[in] value トークンの値です。
     * 
     *  @pre value は '0'～'9' の範囲内で指定してください。
     */
    ALGO_NODISCARD explicit constexpr OperandChar(ValueType value) noexcept;

public:
    /*!
     *  @brief オペランドの値を取得します。
     *
     *  @return トークンの値型に変換した結果を返します。
     */
    ALGO_NODISCARD constexpr ValueType get() const noexcept;

public:
    /*!
     *  @brief 加算処理です。
     *
     *  @param[in] operand 加算するオペランドです。
     *
     *  @return 自身と引数の加算結果を返します。
     * 
     *  演算結果が"有効な値の範囲外"の場合は、nullopt を返します。
     */
    ALGO_NODISCARD constexpr Result add(OperandChar operand) const noexcept;

    /*!
     *  @brief 減算処理です。
     *
     *  @param[in] operand 減算するオペランドです。
     *
     *  @return 自身と引数の減算結果を返します。
     *
     *  演算結果が"有効な値の範囲外"の場合は、nullopt を返します。
     */
    ALGO_NODISCARD constexpr Result sub(OperandChar operand) const noexcept;

    /*!
     *  @brief 乗算処理です。
     *
     *  @param[in] operand 乗算するオペランドです。
     *
     *  @return 自身と引数の乗算結果を返します。
     *
     *  演算結果が"有効な値の範囲外"の場合は、nullopt を返します。
     */
    ALGO_NODISCARD constexpr Result mul(OperandChar operand) const noexcept;

    /*!
     *  @brief 除算処理です。
     *
     *  @param[in] operand 除算するオペランドです。
     *
     *  @return 自身と引数の除算結果を返します。
     * 
     *  0 除算を行おうとした場合は、nullopt を返します。
     */
    ALGO_NODISCARD constexpr Result div(OperandChar operand) const noexcept;

private:
    static constexpr ValueType cMin = '0'; //!< トークン値の最小値
    static constexpr ValueType cMax = '9'; //!< トークン値の最大値

private:
    /*!
     *  @brief オペランドの数値型です。
     */
    using NumericType = std::int8_t;

private:
    static constexpr NumericType cMinOperand = 0; //!< オペランドの最小値です。
    static constexpr NumericType cMaxOperand = 9; //!< オペランドの最大値です。

private:
    /*!
     *  @brief オペランドが有効な数値の範囲内か取得します。
     * 
     *  @param[in] operand オペランドです。
     * 
     *  @retval true  0～9 の範囲内です。
     *  @retval false 範囲外です。
     */
    static constexpr bool inRange_(NumericType operand) noexcept;

    /*!
     *  @brief トークン値をオペランドに変換します。
     *
     *  @param[in] code トークンの値 (文字コード) です。
     *
     *  @return 数字文字 '0'～'9' に対応する数値 0～9 に変換します。
     */
    static constexpr NumericType toOperand_(ValueType code) noexcept;

    /*!
     *  @brief オペランドをトークンに変換します。
     *
     *  @param[in] operand オペランドです。
     * 
     *  @pre operand は 0～9 の範囲内に収めてください。
     * 
     *  @return 数値 0～9 に対応する数字文字 '0'～'9' に変換します。
     */
    static constexpr OperandChar toToken_(NumericType operand) noexcept;

private:
    NumericType mOperand = cMinOperand; //! オペランドの値です。
};
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------
#include "Halloween/Algorithm/OperandChar.hpp"