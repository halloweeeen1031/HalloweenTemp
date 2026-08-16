//------------------------------------------------------------------------------
//! @file
//! @brief     クォータニオンを扱うクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/Length.h"
#include "Halloween/Math/Vector4.h"

// std
#include <optional>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
*  @brief 回転を扱います。
* 
*  @tparam T 浮動小数点数型です。
*/
template<std::floating_point T>
class Quaternion final
{
private:
    /*!
     *  自分自身の型です。
     */
    using Self = Quaternion;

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
     * 
     *  @param[in] axis 正規化された回転軸です。
     *  @param[in] rad  ラジアン単位の回転角です。
     */
    HW_NODISCARD explicit constexpr Quaternion(const AxisType& axis, ValueType rad) noexcept;

public:
    /*!
     *  @brief 長さを取得します。
     * 
     *  @return クォータニオンの長さを返します。
     */
    HW_NODISCARD constexpr LengthType length() const noexcept;

    /*!
    *  @brief 長さの 2 乗を取得します。
    * 
    *  @return クォータニオンの長さの 2 乗を返します。
    */
    HW_NODISCARD constexpr LengthType lengthSquared() const noexcept;

    /*!
     *  @brief 逆クォータニオンを取得します。
     * 
     *  @return 逆クォータニオンを返します。
     * 
     *  逆クォータニオンが存在しない場合は無効値として nullopt を返します。
     */
    HW_NODISCARD constexpr std::optional<Quaternion> inverse() const noexcept;

public:
    /*!
     *  @brief 三方比較演算子です。
     * 
     *  @param[in] other 比較対象です。
     * 
     *  @return 比較結果を返します。
     */
    HW_NODISCARD auto operator<=>(const Quaternion& other) const noexcept = default;

public:
    /*!
     *  @brief '*' 演算子です。
     * 
     *  @param[in] q 乗算するクォータニオンです。
     * 
     *  @return 乗算結果のクォータニオンを返します。
     */
    HW_NODISCARD constexpr Quaternion operator*(const Quaternion& q) const noexcept;

    /*!
     *  @brief '*=' 演算子です。
     * 
     *  @param[in] q 乗算するクォータニオンです。
     * 
     *  @return 乗算結果の自身の参照を返します。
     */
    constexpr Quaternion& operator*=(const Quaternion& q) noexcept;

public:
    T x = cZero; //!< X 成分です。
    T y = cZero; //!< Y 成分です。
    T z = cZero; //!< Z 成分です。
    T w = cZero; //!< W 成分です。
};
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/Quaternion.hpp"