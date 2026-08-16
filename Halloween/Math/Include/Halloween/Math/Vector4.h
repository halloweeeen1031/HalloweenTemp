//------------------------------------------------------------------------------
//! @file
//! @brief     4 成分の 3 次元ベクトルを表すクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Concept.h"
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/Length.h"
#include "Halloween/Math/MacroDefine.h"

// std
#include <compare>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief 4 成分の 3 次元空間上の座標を表すタグです。
 */
struct PositionTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr PositionTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief 4 成分の 3 次元空間上のベクトルを表すタグです。
 */
struct VectorTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr VectorTag() noexcept = default;
};
//------------------------------------------------------------------------------
inline constexpr PositionTag cPositionTag{};
inline constexpr VectorTag   cVectorTag{};
//------------------------------------------------------------------------------
/*!
 *  @brief 4 成分の 3 次元空間上のベクトルを表します。
 * 
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
class Vector4 final
{
private:
    /*!
     *  @brief 自分自身の型です。
     */
    using Self = Vector4;

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief 長さの型です。
     */
    using LengthType = Length<ValueType>;

public:
    /*!
     *  @brief 三点から外積を計算します。
     * 
     *  @param[in] p_0 第一の座標です。
     *  @param[in] p_1 第二の座標です。
     *  @param[in] p_2 第三の座標です。
     * 
     *  @return 外積の値を返します。
     */
    HW_NODISCARD static constexpr Vector4 Cross(const Vector4& p_0, const Vector4& p_1, const Vector4& p_2) noexcept;

public:
    /*!
     *  @brief コンストラクタです。
     */
    HW_NODISCARD explicit constexpr Vector4() noexcept = default;

    /*!
     *  @brief コンストラクタです。
     * 
     *  @param[in] x_ X 成分です。
     *  @param[in] y_ Y 成分です。
     *  @param[in] z_ Z 成分です。
     *  @param[in] w_ W 成分です。
     */
    HW_NODISCARD explicit constexpr Vector4(ValueType x_, ValueType y_, ValueType z_, ValueType w_) noexcept;

    /*!
     *  @brief 座標として初期化します。
     * 
     *  @param[in]    タグです。
     *  @param[in] x_ X 成分です。
     *  @param[in] y_ Y 成分です。
     *  @param[in] z_ Z 成分です。
     */
    HW_NODISCARD explicit constexpr Vector4(PositionTag, ValueType x_, ValueType y_, ValueType z_) noexcept;

    /*!
     *  @brief ベクトルとして初期化します。
     * 
     *  @param[in]    タグです。
     *  @param[in] x_ X 成分です。
     *  @param[in] y_ Y 成分です。
     *  @param[in] z_ Z 成分です。
     */
    HW_NODISCARD explicit constexpr Vector4(VectorTag, ValueType x_, ValueType y_, ValueType z_) noexcept;

public:
    /*!
    *  @brief ベクトルの長さを取得します。
    * 
    *  @return ベクトルの長さを返します。
    */
    HW_NODISCARD constexpr LengthType length() const noexcept;

    /*!
     *  @brief ベクトルを正規化します。
     *
     *  @pre ゼロベクトルでは呼び出さないようにしてください。
     */
    constexpr void normalize() noexcept;

    /*!
     *  @brief 内積を計算します。
     * 
     *  @param[in] v 内積を計算するベクトルです。
     * 
     *  @return 内積の値を返します。
     */
    HW_NODISCARD constexpr ValueType dot(const Vector4& v) const noexcept;

    /*!
     *  @brief 外積を計算します。
     * 
     *  @param[in] v 外積を計算するベクトルです。
     * 
     *  @return 外積の値を返します。
     */
    HW_NODISCARD constexpr Vector4 cross(const Vector4& v) const noexcept;

public:
    /*!
     *  @brief 三方比較演算子です。
     * 
     *  @param[in] other 比較対象です。
     * 
     *  @return 比較結果を返します。
     */
    HW_NODISCARD auto operator<=>(const Vector4& other) const noexcept = default;

public:
    /*!
     *  @brief '+' 演算子です。
     * 
     *  @param[in] v 加算するベクトルです。
     * 
     *  @return 加算結果のベクトルを返します。
     */
    HW_NODISCARD constexpr Vector4 operator+(const Vector4& v) const noexcept;

    /*!
     *  @brief '-' 演算子です。
     * 
     *  @param[in] v 減算するベクトルです。
     * 
     *  @return 減算結果のベクトルを返します。
     */
    HW_NODISCARD constexpr Vector4 operator-(const Vector4& v) const noexcept;

    /*!
     *  @brief '+=' 演算子です。
     * 
     *  @param[in] v 加算するベクトルです。
     * 
     *  @return 加算結果の自身の参照を返します。
     */
    constexpr Vector4& operator+=(const Vector4& v) noexcept;

    /*!
     *  @brief '-=' 演算子です。
     * 
     *  @param[in] v 減算するベクトルです。
     * 
     *  @return 減算結果の自身の参照を返します。
     */
    constexpr Vector4& operator-=(const Vector4& v) noexcept;

public:
    /*!
     *  @brief * 演算子です。
     * 
     *  @param[in] scalar 乗算するスカラー値です。
     * 
     *  @return 乗算結果のベクトルを返します。
     */
    HW_NODISCARD constexpr Vector4 operator*(ValueType scalar) const noexcept;

    /*!
    *  @brief '/' 演算子です。
    * 
    *  @param[in] scalar 除算するスカラー値です。
    * 
    *  @return 除算結果のベクトルを返します。
    */
    HW_NODISCARD constexpr Vector4 operator/(ValueType scalar) const noexcept;

    /*!
     *  @brief '*=' 演算子です。
     * 
     *  @param[in] scalar 乗算するスカラー値です。
     * 
     *  @return 乗算結果の自身の参照を返します。
     */
    constexpr Vector4& operator*=(ValueType scalar) noexcept;

    /*!
     *  @brief '/=' 演算子です。
     * 
     *  @param[in] scalar 除算するスカラー値です。
     * 
     *  @pre 引数 scalar は 0 以外の値を指定してください。
     * 
     *  @return 除算結果の自身の参照を返します。
     */
    constexpr Vector4& operator/=(ValueType scalar) noexcept;

public:
    ValueType x = cZero<ValueType>;  //!< X 成分です。
    ValueType y = cZero<ValueType>;  //!< Y 成分です。
    ValueType z = cZero<ValueType>;  //!< Z 成分です。
    ValueType w = cZero<ValueType>;  //!< W 成分です。
};
//------------------------------------------------------------------------------
using Vector4f  = Vector4<float>;
using Vector4d  = Vector4<double>;
using Vector4ld = Vector4<long double>;
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/Vector4.hpp"