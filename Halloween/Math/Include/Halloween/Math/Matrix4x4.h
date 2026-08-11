//------------------------------------------------------------------------------
/*! @file
 *  @brief     行列を表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Vector4.h"

// std
#include <concepts>
#include <optional>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief    行列を表します。
 *  @details  行優先です。
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
struct Matrix4x4 final
{
private:
    //!< 自分自身の型です。
    using Self = Matrix4x4;

private:
    // TODO() 共通定義に移行する
    static constexpr T cZero = static_cast<T>(0);  //!< ゼロ値です。
    static constexpr T cOne  = static_cast<T>(1);  //!< 単位値です。

public:
    /*!
     *  @brief 値の型です。
     */
    using ValueType = T;

    /*!
     *  @brief 行の型です。
     */
    using RowType = Vector4<ValueType>;

    /*!
     *  @brief ベクトルの型です。
     */
    using VectorType = Vector4<ValueType>;

public:
    /*!
    *  @brief  単位行列を取得します。
    *  @return 単位行列を返します。
    */
    [[nodiscard]]
    static constexpr Matrix4x4 Identity() noexcept;

public:
    /*!
    *  @brief        スケーリング行列を取得します。
    *  @param [in] x X 軸のスケーリング値です。
    *  @param [in] y Y 軸のスケーリング値です。
    *  @param [in] z Z 軸のスケーリング値です。
    *  @return       スケーリング行列を返します。
    */
    [[nodiscard]]
    static constexpr Matrix4x4 Scale(ValueType x, ValueType y, ValueType z) noexcept;

public:
    /*!
    *  @brief          X 軸の回転行列を取得します。
    *  @param [in] rad 回転角度 [ラジアン] です。
    *  @return         X 軸の回転行列を返します。
    */
    [[nodiscard]]
    static constexpr Matrix4x4 RotationX(ValueType rad) noexcept;

    /*!
    *  @brief          Y 軸の回転行列を取得します。
    *  @param [in] rad 回転角度 [ラジアン] です。
    *  @return         Y 軸の回転行列を返します。
    */
    [[nodiscard]]
    static constexpr Matrix4x4 RotationY(ValueType rad) noexcept;

    /*!
    *  @brief          Z 軸の回転行列を取得します。
    *  @param [in] rad 回転角度 [ラジアン] です。
    *  @return         Z 軸の回転行列を返します。
    */
    [[nodiscard]]
    static constexpr Matrix4x4 RotationZ(ValueType rad) noexcept;

public:
    /*!
    *  @brief        平行移動行列を取得します。
    *  @param [in] x X 軸に対する移動量です。
    *  @param [in] y Y 軸に対する移動量です。
    *  @param [in] z Z 軸に対する移動量です。
    *  @return       平行移動行列を返します。
    */
    [[nodiscard]]
    static constexpr Matrix4x4 Translation(ValueType x, ValueType y, ValueType z) noexcept;

public:
    /*!
     *  @brief   コンストラクタです。
     *  @details ゼロ行列を初期値として設定します。
     */
    [[nodiscard]]
    explicit constexpr Matrix4x4() noexcept = default;

    /*!
     *  @brief             コンストラクタです。
     *  @param [in] m_0_0_ 0 行 0 列の成分です。
     *  @param [in] m_0_1_ 0 行 1 列の成分です。
     *  @param [in] m_0_2_ 0 行 2 列の成分です。
     *  @param [in] m_0_3_ 0 行 3 列の成分です。
     *  @param [in] m_1_0_ 1 行 0 列の成分です。
     *  @param [in] m_1_1_ 1 行 1 列の成分です。
     *  @param [in] m_1_2_ 1 行 2 列の成分です。
     *  @param [in] m_1_3_ 1 行 3 列の成分です。
     *  @param [in] m_2_0_ 2 行 0 列の成分です。
     *  @param [in] m_2_1_ 2 行 1 列の成分です。
     *  @param [in] m_2_2_ 2 行 2 列の成分です。
     *  @param [in] m_2_3_ 2 行 3 列の成分です。
     *  @param [in] m_3_0_ 3 行 0 列の成分です。
     *  @param [in] m_3_1_ 3 行 1 列の成分です。
     *  @param [in] m_3_2_ 3 行 2 列の成分です。
     *  @param [in] m_3_3_ 3 行 3 列の成分です。
     */
    [[nodiscard]]
    explicit constexpr Matrix4x4(ValueType m_0_0_, ValueType m_0_1_, ValueType m_0_2_, ValueType m_0_3_,
                                 ValueType m_1_0_, ValueType m_1_1_, ValueType m_1_2_, ValueType m_1_3_,
                                 ValueType m_2_0_, ValueType m_2_1_, ValueType m_2_2_, ValueType m_2_3_,
                                 ValueType m_3_0_, ValueType m_3_1_, ValueType m_3_2_, ValueType m_3_3_) noexcept;

    /*!
     *  @brief            コンストラクタです。
     *  @param [in] row_0 0 行目の成分です。
     *  @param [in] row_1 1 行目の成分です。
     *  @param [in] row_2 2 行目の成分です。
     *  @param [in] row_3 3 行目の成分です。
     */
    [[nodiscard]]
    explicit constexpr Matrix4x4(const RowType& row_0, const RowType& row_1, const RowType& row_2, const RowType& row_3) noexcept;

public:
    /*!
     *  @brief            行の成分を取得します。
     *  @param [in] index 行のインデックスです。
     *  @return           指定インデックスの行の成分を返します。
     */
    [[nodiscard]]
    constexpr VectorType getRow(std::uint8_t index) const noexcept;

    /*!
    *  @brief            列の成分を取得します。
    *  @param [in] index 列のインデックスです。
    *  @return           指定インデックスの列の成分を返します。
    */
    [[nodiscard]]
    constexpr VectorType getColumn(std::uint8_t index) const noexcept;

public:
    /*!
     *  @brief   逆行列を取得します。
     *  @return  逆行列を返します。
     *  @details 逆行列が存在しない場合は無効値として nullopt を返します。
     */
    [[nodiscard]]
    constexpr std::optional<Matrix4x4> inverse() const noexcept;

    /*!
     *  @brief   転置行列を取得します。
     *  @return  転置行列を返します。
     *  @details 回転行列は、転置行列と逆行列が同一になります。
     */
    [[nodiscard]]
    constexpr Matrix4x4 transpose() const noexcept;

public:
    /*!
     *  @brief            == 演算子です。
     *  @param [in] other 比較対象です。
     *  @return           等しい場合は true 、それ以外の場合は false を返します。
     */
    [[nodiscard]]
    bool operator==(const Matrix4x4& other) const noexcept = default;

    /*!
     *  @brief          *= 演算子です。
     *  @param [in] mtx 乗算する行列です。
     *  @return         乗算結果の自身の参照を返します。
     */
    constexpr Matrix4x4& operator*=(const Matrix4x4& mtx) noexcept;

    /*!
     *  @brief          * 演算子です。
     *  @param [in] mtx 乗算する行列です。
     *  @return         乗算結果の行列を返します。
     */
    [[nodiscard]]
    constexpr Matrix4x4 operator*(const Matrix4x4& mtx) const noexcept;

public:
    /*!
     *  @brief        * 演算子です。
     *  @param [in] v 乗算する列ベクトルです。
     *  @return       乗算結果のベクトルを返します。
     */
    [[nodiscard]]
    constexpr VectorType operator*(const VectorType& v) const noexcept;

public:
    ValueType m_0_0 = cZero;  //!< 0 行 0 列の成分
    ValueType m_0_1 = cZero;  //!< 0 行 1 列の成分
    ValueType m_0_2 = cZero;  //!< 0 行 2 列の成分
    ValueType m_0_3 = cZero;  //!< 0 行 3 列の成分

    ValueType m_1_0 = cZero;  //!< 1 行 0 列の成分
    ValueType m_1_1 = cZero;  //!< 1 行 1 列の成分
    ValueType m_1_2 = cZero;  //!< 1 行 2 列の成分
    ValueType m_1_3 = cZero;  //!< 1 行 3 列の成分

    ValueType m_2_0 = cZero;  //!< 2 行 0 列の成分
    ValueType m_2_1 = cZero;  //!< 2 行 1 列の成分
    ValueType m_2_2 = cZero;  //!< 2 行 2 列の成分
    ValueType m_2_3 = cZero;  //!< 2 行 3 列の成分

    ValueType m_3_0 = cZero;  //!< 3 行 0 列の成分
    ValueType m_3_1 = cZero;  //!< 3 行 1 列の成分
    ValueType m_3_2 = cZero;  //!< 3 行 2 列の成分
    ValueType m_3_3 = cZero;  //!< 3 行 3 列の成分
};
//------------------------------------------------------------------------------
/*!
 *  @brief エイリアス
 */
//------------------------------------------------------------------------------
using Matrix4x4f  = Matrix4x4<float>;
using Matrix4x4d  = Matrix4x4<double>;
using Matrix4x4ld = Matrix4x4<long double>;
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/Matrix4x4.hpp"