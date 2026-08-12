//------------------------------------------------------------------------------
/*! @file
*  @brief     クォータニオンを扱うクラスです。
*  @author    Halloween
*  @copyright (C) Halloween
*/
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Length.h"
#include "Halloween/Math/Vector4.h"

// std
#include <optional>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
*  @brief    回転を扱います。
*  @tparam T 浮動小数点数型です。
*/
template<std::floating_point T>
struct Quaternion final
{
private:
    //!< 自分自身の型です。
    using Self = Quaternion;

private:
    // TODO() 共通定義に移行する
    static constexpr T cZero = static_cast<T>(0);   //!< ゼロ値です。
    static constexpr T cOne  = static_cast<T>(1);   //!< 単位値です。
    static constexpr T cHalf = static_cast<T>(0.5); //!< 1/2 を行うための値です。

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief 回転軸の型です。
     */
    using AxisType = Vector4<ValueType>;

    /*!
     *  @brief ベクトルの型です。
     */
    using VectorType = Vector4<ValueType>;

    /*!
     *  @brief 長さの型です。
     */
    using LengthType = Length<ValueType>;

public:
    /*!
     *  @brief コンストラクタです。
     *  @param [in] axis 正規化された回転軸です。
     *  @param [in] rad  回転角 [ラジアン] です。
     */
    [[nodiscard]]
    explicit constexpr Quaternion(const AxisType& axis, ValueType rad) noexcept;

public:
    /*!
     *  @brief  長さを取得します。
     *  @return クォータニオンの長さを返します。
     */
    constexpr LengthType length() const noexcept;

    /*!
    *  @brief  長さの 2 乗を取得します。
    *  @return クォータニオンの長さの 2 乗を返します。
    */
    constexpr LengthType lengthSquared() const noexcept;

    /*!
     *  @brief   逆クォータニオンを取得します。
     *  @return  逆クォータニオンを返します。
     *  @details 逆クォータニオンが存在しない場合は無効値として nullopt を返します。
     */
    [[nodiscard]]
    constexpr std::optional<Quaternion> inverse() const noexcept;

public:
    /*!
     *  @brief            三方比較演算子です。
     *  @param [in] other 比較対象です。
     *  @return           比較結果を返します。
     */
    [[nodiscard]]
    auto operator<=>(const Quaternion& other) const noexcept = default;

public:
    /*!
     *  @brief        * 演算子です。
     *  @param [in] q 乗算するクォータニオンです。
     *  @return       乗算結果のクォータニオンを返します。
     */
    [[nodiscard]]
    constexpr Quaternion operator*(const Quaternion& q) const noexcept;

    /*!
     *  @brief        *= 演算子です。
     *  @param [in] q 乗算するクォータニオンです。
     *  @return       乗算結果の自身の参照を返します。
     */
    constexpr Quaternion& operator*=(const Quaternion& q) noexcept;

public:
    T x = cZero; //!< 位置
    T y = cZero; //!< 位置
    T z = cZero; //!< 位置
    T w = cZero; //!< 位置
};
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/Quaternion.hpp"