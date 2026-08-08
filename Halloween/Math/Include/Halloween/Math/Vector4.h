//------------------------------------------------------------------------------
/*! @file
 *  @brief     4 成分の 3 次元ベクトルを表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Length.h"

// std
#include <cmath>
#include <concepts>
#include <compare>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief 4 成分の 3 次元空間上の座標を表すタグです。
 */
struct PositionTag final
{
    //!< コンストラクタです。
    explicit constexpr PositionTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief 4 成分の 3 次元空間上のベクトルを表すタグです。
 */
struct VectorTag final
{
    //!< コンストラクタです。
    explicit constexpr VectorTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief    4 成分の 3 次元空間上のベクトルを表します。
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
struct Vector4 final
{
private:
    //!< 自分自身の型です。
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
     *  @brief コンストラクタです。
     */
    explicit constexpr Vector4() noexcept = default;

    /*!
     *  @brief      コンストラクタです。
     *  @param [in] x_ X 成分
     *  @param [in] y_ Y 成分
     *  @param [in] z_ Z 成分
     *  @param [in] w_ W 成分
     */
    explicit constexpr Vector4(ValueType x_, ValueType y_, ValueType z_, ValueType w_) noexcept
        : x{x_}
        , y{y_}
        , z{z_}
        , w{w_}
    {}

    /*!
     *  @brief      座標として初期化します。
     *  @param [in]    タグ
     *  @param [in] x_ X 成分
     *  @param [in] y_ Y 成分
     *  @param [in] z_ Z 成分
     */
    explicit constexpr Vector4(PositionTag, ValueType x_, ValueType y_, ValueType z_) noexcept
        : Self(x_, y_, z_, static_cast<ValueType>(1))
    {}

    /*!
     *  @brief      ベクトルとして初期化します。
     *  @param [in]    タグ
     *  @param [in] x_ X 成分
     *  @param [in] y_ Y 成分
     *  @param [in] z_ Z 成分
     */
    explicit constexpr Vector4(VectorTag, ValueType x_, ValueType y_, ValueType z_) noexcept
        : Self(x_, y_, z_, static_cast<ValueType>(0))
    {}

public:
    /*!
     *  @brief            三方比較演算子です。
     *  @param [in] other 比較対象です。
     *  @return           比較結果を返します。
     */
    auto operator<=>(const Vector4& other) const noexcept = default;

public:
    /*!
     *  @brief            + 演算子です。
     *  @param [in] other 加算するベクトルです。
     *  @return           加算結果のベクトルを返します。
     */
    [[nodiscard]]
    constexpr Vector4 operator+(const Vector4& other) const noexcept
    {
        Self v = *this;
        {
            v += other;
        }
        return v;
    }

    /*!
     *  @brief            - 演算子です。
     *  @param [in] other 減算するベクトルです。
     *  @return           減算結果のベクトルを返します。
     */
    [[nodiscard]]
    constexpr Vector4 operator-(const Vector4& other) const noexcept
    {
        Self v = *this;
        {
            v -= other;
        }
        return v;
    }

    /*!
     *  @brief             * 演算子です。
     *  @param [in] scalar 乗算するスカラー値です。
     *  @return            乗算結果のベクトルを返します。
     */
    [[nodiscard]]
    constexpr Vector4 operator*(ValueType scalar) const noexcept
    {
        Self v = *this;
        {
            v *= scalar;
        }
        return v;
    }

    /*!
     *  @brief            += 演算子です。
     *  @param [in] other 加算するベクトルです。
     *  @return           加算結果の自身の参照を返します。
     */
    constexpr Vector4& operator+=(const Vector4& other) noexcept
    {
        x += other.x;
        y += other.y;
        z += other.z;
        w += other.w;
        return *this;
    }

    /*!
     *  @brief            -= 演算子です。
     *  @param [in] other 減算するベクトルです。
     *  @return           減算結果の自身の参照を返します。
     */
    constexpr Vector4& operator-=(const Vector4& other) noexcept
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        w -= other.w;
        return *this;
    }

    /*!
     *  @brief             *= 演算子です。
     *  @param [in] scalar 乗算するスカラー値です。
     *  @return            乗算結果の自身の参照を返します。
     */
    constexpr Vector4& operator*=(ValueType scalar) noexcept
    {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        w *= scalar;
        return *this;
    }

public:
    /*!
     *  @brief  ベクトルの長さを取得します。
     *  @return ベクトルの長さを返します。
     */
    [[nodiscard]]
    constexpr LengthType length() const noexcept
    {
        const LengthType len{std::sqrt((x * x) + (y * y) + (z * z) + (w * w))};
        return len;
    }

public:
    /*!
     *  @brief ベクトルを正規化します。
     */
    constexpr void normalize() const noexcept
    {
        const LengthType len = length();

        *this /= len.value;
    }

public:
    /*!
     *  @brief            内積を計算します。
     *  @param [in] other 内積を計算するベクトルです。
     *  @return           内積の値を返します。
     */
    [[nodiscard]]
    constexpr ValueType dot(const Vector4& other) const noexcept
    {
        const ValueType d = (x * other.x) + (y * other.y) + (z * other.z) + (w * other.w);
        return d;
    }

    /*!
     *  @brief            外積を計算します。
     *  @param [in] other 外積を計算するベクトルです。
     *  @return           外積の値を返します。
     */
    [[nodiscard]]
    constexpr Vector4 cross(const Vector4& other) const noexcept
    {
        const Vector4 c
        {
            VectorTag{},
            (y * other.z) - (z * other.y),
            (z * other.x) - (x * other.z),
            (x * other.y) - (y * other.x)
        };
        return c;
    }

    /*!
     *  @brief          三点から外積を計算します。
     *  @param [in] p_0 第一の座標です。
     *  @param [in] p_1 第二の座標です。
     *  @param [in] p_2 第三の座標です。
     *  @return         外積の値を返します。
     */
    [[nodiscard]]
    static constexpr Vector4 Cross(const Vector4& p_0, const Vector4& p_1, const Vector4& p_2) noexcept
    {
        // 座標からベクトルを作成
        const Vector4 v0 = p_1 - p_0;
        const Vector4 v1 = p_2 - p_1;

        return v0.cross(v1);
    }

public:
    ValueType x = static_cast<ValueType>(0);  //!< X 成分
    ValueType y = static_cast<ValueType>(0);  //!< Y 成分
    ValueType z = static_cast<ValueType>(0);  //!< Z 成分
    ValueType w = static_cast<ValueType>(0);  //!< W 成分
};
//------------------------------------------------------------------------------
/*!
 *  @brief エイリアス
 */
//------------------------------------------------------------------------------
using Vector4f  = Vector4<float>;
using Vector4d  = Vector4<double>;
using Vector4ld = Vector4<long double>;
//------------------------------------------------------------------------------
/*!
 *  @brief 定数
 */
//------------------------------------------------------------------------------
static constexpr PositionTag cPositionTag{};
static constexpr VectorTag   cVectorTag{};
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------