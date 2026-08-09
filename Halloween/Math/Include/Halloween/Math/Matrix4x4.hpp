//------------------------------------------------------------------------------
/*! @file
*  @brief     マトリクスを表すクラスです。
*  @author    Halloween
*  @copyright (C) Halloween
*/
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Matrix4x4.h"

// std
#include <cassert>
#include <cmath>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  性質群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T> Matrix4x4<T>::Identity() noexcept
{
    Matrix4x4 mtx{};
    {
        mtx.m_0_0 = cOne;
        mtx.m_1_1 = cOne;
        mtx.m_2_2 = cOne;
        mtx.m_3_3 = cOne;
    }
    return mtx;
}
//------------------------------------------------------------------------------
/*!
 *  拡大縮小群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T> Matrix4x4<T>::Scale(const ValueType x, const ValueType y, const ValueType z) noexcept
{
    Matrix4x4 mtx{};
    {
        mtx.m_0_0 = x;
        mtx.m_1_1 = y;
        mtx.m_2_2 = z;
        mtx.m_3_3 = cOne;
    }
    return mtx;
}
//------------------------------------------------------------------------------
/*!
 *  回転群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T> Matrix4x4<T>::RotationX(const ValueType rad) noexcept
{
    const ValueType cos = std::cos(rad);
    const ValueType sin = std::sin(rad);

    Matrix4x4 mtx{};
    {
        mtx.m_0_0 = cOne;

        mtx.m_1_1 = cos;
        mtx.m_1_2 = -sin;

        mtx.m_2_1 = sin;
        mtx.m_2_2 = cos;

        mtx.m_3_3 = cOne;
    }
    return mtx;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T> Matrix4x4<T>::RotationY(const ValueType rad) noexcept
{
    const ValueType cos = std::cos(rad);
    const ValueType sin = std::sin(rad);

    Matrix4x4 mtx{};
    {
        mtx.m_0_0 = cos;
        mtx.m_0_2 = sin;

        mtx.m_1_1 = cOne;

        mtx.m_2_0 = -sin;
        mtx.m_2_2 = cos;

        mtx.m_3_3 = cOne;
    }
    return mtx;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T> Matrix4x4<T>::RotationZ(const ValueType rad) noexcept
{
    const ValueType cos = std::cos(rad);
    const ValueType sin = std::sin(rad);

    Matrix4x4 mtx{};
    {
        mtx.m_0_0 = cos;
        mtx.m_0_1 = -sin;

        mtx.m_1_0 = sin;
        mtx.m_1_1 = cos;

        mtx.m_2_2 = cOne;

        mtx.m_3_3 = cOne;
    }
    return mtx;
}
//------------------------------------------------------------------------------
/*!
 *  平行移動群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T> Matrix4x4<T>::Translation(const ValueType x, const ValueType y, const ValueType z) noexcept
{
    Matrix4x4 mtx{};
    {
        mtx.m_0_0 = cOne;
        mtx.m_0_3 = x;
     
        mtx.m_1_1 = cOne;
        mtx.m_1_3 = y;
        
        mtx.m_2_2 = cOne;
        mtx.m_2_3 = z;

        mtx.m_3_3 = cOne;
    }
    return mtx;
}
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T>::Matrix4x4(const ValueType m_0_0_, const ValueType m_0_1_, const ValueType m_0_2_, const ValueType m_0_3_,
                                  const ValueType m_1_0_, const ValueType m_1_1_, const ValueType m_1_2_, const ValueType m_1_3_, 
                                  const ValueType m_2_0_, const ValueType m_2_1_, const ValueType m_2_2_, const ValueType m_2_3_, 
                                  const ValueType m_3_0_, const ValueType m_3_1_, const ValueType m_3_2_, const ValueType m_3_3_) noexcept
    : m_0_0{m_0_0_}
    , m_0_1{m_0_1_}
    , m_0_2{m_0_2_}
    , m_0_3{m_0_3_}

    , m_1_0{m_1_0_}
    , m_1_1{m_1_1_}
    , m_1_2{m_1_2_}
    , m_1_3{m_1_3_}

    , m_2_0{m_2_0_}
    , m_2_1{m_2_1_}
    , m_2_2{m_2_2_}
    , m_2_3{m_2_3_}

    , m_3_0{m_3_0_}
    , m_3_1{m_3_1_}
    , m_3_2{m_3_2_}
    , m_3_3{m_3_3_}
{}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T>::Matrix4x4(const RowType& row_0, const RowType& row_1, const RowType& row_2, const RowType& row_3) noexcept
    : Self(row_0.x, row_0.y, row_0.z, row_0.w,
           row_1.x, row_1.y, row_1.z, row_1.w,
           row_2.x, row_2.y, row_2.z, row_2.w,
           row_3.x, row_3.y, row_3.z, row_3.w)
{}
//------------------------------------------------------------------------------
/*!
 *  成分取得群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T>::VectorType Matrix4x4<T>::getRow(const std::uint8_t index) const noexcept
{
    switch (index)
    {
    case 0:
    {
        return VectorType(m_0_0, m_0_1, m_0_2, m_0_3);
    }
    case 1:
    {
        return VectorType(m_1_0, m_1_1, m_1_2, m_1_3);
    }
    case 2:
    {
        return VectorType(m_2_0, m_2_1, m_2_2, m_2_3);
    }
    case 3:
    {
        return VectorType(m_3_0, m_3_1, m_3_2, m_3_3);
    }
    }

    assert(false && "行のインデックスが範囲外です。");
    return VectorType();
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T>::VectorType Matrix4x4<T>::getColumn(const std::uint8_t index) const noexcept
{
    switch (index)
    {
    case 0:
    {
        return VectorType(m_0_0, m_1_0, m_2_0, m_3_0);
    }
    case 1:
    {
        return VectorType(m_0_1, m_1_1, m_2_1, m_3_1);
    }
    case 2:
    {
        return VectorType(m_0_2, m_1_2, m_2_2, m_3_2);
    }
    case 3:
    {
        return VectorType(m_0_3, m_1_3, m_2_3, m_3_3);
    }
    }

    assert(false && "列のインデックスが範囲外です。");
    return VectorType();
}
//------------------------------------------------------------------------------
/*!
 *  マトリクス操作群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr std::optional<Matrix4x4<T>> Matrix4x4<T>::inverse() const noexcept
{
    // 余因子行列の各成分の計算
    const ValueType c_0_0 = (m_1_1 * (m_2_2 * m_3_3 - m_2_3 * m_3_2) 
                             - m_1_2 * (m_2_1 * m_3_3 - m_2_3 * m_3_1) 
                             + m_1_3 * (m_2_1 * m_3_2 - m_2_2 * m_3_1));
    const ValueType c_0_1 = -(m_1_0 * (m_2_2 * m_3_3 - m_2_3 * m_3_2) 
                              - m_1_2 * (m_2_0 * m_3_3 - m_2_3 * m_3_0) 
                              + m_1_3 * (m_2_0 * m_3_2 - m_2_2 * m_3_0));
    const ValueType c_0_2 = (m_1_0 * (m_2_1 * m_3_3 - m_2_3 * m_3_1) 
                             - m_1_1 * (m_2_0 * m_3_3 - m_2_3 * m_3_0) 
                             + m_1_3 * (m_2_0 * m_3_1 - m_2_1 * m_3_0));
    const ValueType c_0_3 = -(m_1_0 * (m_2_1 * m_3_2 - m_2_2 * m_3_1) 
                              - m_1_1 * (m_2_0 * m_3_2 - m_2_2 * m_3_0) 
                              + m_1_2 * (m_2_0 * m_3_1 - m_2_1 * m_3_0));

    const ValueType c_1_0 = -(m_0_1 * (m_2_2 * m_3_3 - m_2_3 * m_3_2) 
                              - m_0_2 * (m_2_1 * m_3_3 - m_2_3 * m_3_1) 
                              + m_0_3 * (m_2_1 * m_3_2 - m_2_2 * m_3_1));
    const ValueType c_1_1 = (m_0_0 * (m_2_2 * m_3_3 - m_2_3 * m_3_2) 
                             - m_0_2 * (m_2_0 * m_3_3 - m_2_3 * m_3_0) 
                             + m_0_3 * (m_2_0 * m_3_2 - m_2_2 * m_3_0));
    const ValueType c_1_2 = -(m_0_0 * (m_2_1 * m_3_3 - m_2_3 * m_3_1) 
                              - m_0_1 * (m_2_0 * m_3_3 - m_2_3 * m_3_0) 
                              + m_0_3 * (m_2_0 * m_3_1 - m_2_1 * m_3_0));
    const ValueType c_1_3 = (m_0_0 * (m_2_1 * m_3_2 - m_2_2 * m_3_1) 
                             - m_0_1 * (m_2_0 * m_3_2 - m_2_2 * m_3_0) 
                             + m_0_2 * (m_2_0 * m_3_1 - m_2_1 * m_3_0));

    const ValueType c_2_0 = (m_0_1 * (m_1_2 * m_3_3 - m_1_3 * m_3_2) 
                             - m_0_2 * (m_1_1 * m_3_3 - m_1_3 * m_3_1) 
                             + m_0_3 * (m_1_1 * m_3_2 - m_1_2 * m_3_1));
    const ValueType c_2_1 = -(m_0_0 * (m_1_2 * m_3_3 - m_1_3 * m_3_2) 
                              - m_0_2 * (m_1_0 * m_3_3 - m_1_3 * m_3_0) 
                              + m_0_3 * (m_1_0 * m_3_2 - m_1_2 * m_3_0));
    const ValueType c_2_2 = (m_0_0 * (m_1_1 * m_3_3 - m_1_3 * m_3_1) 
                             - m_0_1 * (m_1_0 * m_3_3 - m_1_3 * m_3_0) 
                             + m_0_3 * (m_1_0 * m_3_1 - m_1_1 * m_3_0));
    const ValueType c_2_3 = (m_0_0 * (m_1_1 * m_3_2 - m_1_2 * m_3_1) 
                             - m_0_1 * (m_1_0 * m_3_2 - m_1_2 * m_3_0) 
                             + m_0_2 * (m_1_0 * m_3_1 - m_1_1 * m_3_0));

    const ValueType c_3_0 = -(m_0_1 * (m_1_2 * m_2_3 - m_1_3 * m_2_2) 
                              - m_0_2 * (m_1_1 * m_2_3 - m_1_3 * m_2_1) 
                              + m_0_3 * (m_1_1 * m_2_2 - m_1_2 * m_2_1));
    const ValueType c_3_1 = (m_0_0 * (m_1_2 * m_2_3 - m_1_3 * m_2_2) 
                             - m_0_2 * (m_1_0 * m_2_3 - m_1_3 * m_2_0) 
                             + m_0_3 * (m_1_0 * m_2_2 - m_1_2 * m_2_0));
    const ValueType c_3_2 = -(m_0_0 * (m_1_1 * m_2_3 - m_1_3 * m_2_1) 
                              - m_0_1 * (m_1_0 * m_2_3 - m_1_3 * m_2_0) 
                              + m_0_3 * (m_1_0 * m_2_1 - m_1_1 * m_2_0));
    const ValueType c_3_3 = (m_0_0 * (m_1_1 * m_2_2 - m_1_2 * m_2_1) 
                             - m_0_1 * (m_1_0 * m_2_2 - m_1_2 * m_2_0)
                             + m_0_2 * (m_1_0 * m_2_1 - m_1_1 * m_2_0));

    const ValueType det = ((m_0_0 * c_0_0) + (m_0_1 * c_0_1) + (m_0_2 * c_0_2) + (m_0_3 * c_0_3));
    if (det == static_cast<ValueType>(0))
    {
        // NOTE() 元のマトリクスの行列式が 0 の場合、逆行列は存在しません。
        return std::nullopt;
    }

    // 計算速度の向上のため、逆数に変換する
    const ValueType inv_det = (static_cast<ValueType>(1) / det);

    // 余因子行列を転置する
    Matrix4x4 mtx{};
    {
        mtx.m_0_0 = (c_0_0 * inv_det);
        mtx.m_0_1 = (c_1_0 * inv_det);
        mtx.m_0_2 = (c_2_0 * inv_det);
        mtx.m_0_3 = (c_3_0 * inv_det);

        mtx.m_1_0 = (c_0_1 * inv_det);
        mtx.m_1_1 = (c_1_1 * inv_det);
        mtx.m_1_2 = (c_2_1 * inv_det);
        mtx.m_1_3 = (c_3_1 * inv_det);

        mtx.m_2_0 = (c_0_2 * inv_det);
        mtx.m_2_1 = (c_1_2 * inv_det);
        mtx.m_2_2 = (c_2_2 * inv_det);
        mtx.m_2_3 = (c_3_2 * inv_det);

        mtx.m_3_0 = (c_0_3 * inv_det);
        mtx.m_3_1 = (c_1_3 * inv_det);
        mtx.m_3_2 = (c_2_3 * inv_det);
        mtx.m_3_3 = (c_3_3 * inv_det);
    }
    return mtx;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T> Matrix4x4<T>::transpose() const noexcept
{
    Matrix4x4 mtx{};
    {
        mtx.m_0_0 = m_0_0;
        mtx.m_0_1 = m_1_0;
        mtx.m_0_2 = m_2_0;
        mtx.m_0_3 = m_3_0;
    }
    {
        mtx.m_1_0 = m_0_1;
        mtx.m_1_1 = m_1_1;
        mtx.m_1_2 = m_2_1;
        mtx.m_1_3 = m_3_1;
    }
    {
        mtx.m_2_0 = m_0_2;
        mtx.m_2_1 = m_1_2;
        mtx.m_2_2 = m_2_2;
        mtx.m_2_3 = m_3_2;
    }
    {
        mtx.m_3_0 = m_0_3;
        mtx.m_3_1 = m_1_3;
        mtx.m_3_2 = m_2_3;
        mtx.m_3_3 = m_3_3;
    }
    return mtx;
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (マトリクス同士)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T>& Matrix4x4<T>::operator*=(const Matrix4x4& mtx) noexcept
{
    // NOTE() 計算をしやすくするために、行列の各行をベクトルとして扱う
    const VectorType row_0 = getRow(0);
    const VectorType row_1 = getRow(1);
    const VectorType row_2 = getRow(2);
    const VectorType row_3 = getRow(3);

    // NOTE() 計算をしやすくするために、行列の各列をベクトルとして扱う
    const VectorType col_0 = mtx.getColumn(0);
    const VectorType col_1 = mtx.getColumn(1);
    const VectorType col_2 = mtx.getColumn(2);
    const VectorType col_3 = mtx.getColumn(3);

    m_0_0 = row_0.dot(col_0);
    m_0_1 = row_0.dot(col_1);
    m_0_2 = row_0.dot(col_2);
    m_0_3 = row_0.dot(col_3);

    m_1_0 = row_1.dot(col_0);
    m_1_1 = row_1.dot(col_1);
    m_1_2 = row_1.dot(col_2);
    m_1_3 = row_1.dot(col_3);

    m_2_0 = row_2.dot(col_0);
    m_2_1 = row_2.dot(col_1);
    m_2_2 = row_2.dot(col_2);
    m_2_3 = row_2.dot(col_3);

    m_3_0 = row_3.dot(col_0);
    m_3_1 = row_3.dot(col_1);
    m_3_2 = row_3.dot(col_2);
    m_3_3 = row_3.dot(col_3);

    return (*this);
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T> Matrix4x4<T>::operator*(const Matrix4x4& mtx) const noexcept
{
    Self tmp = (*this);
    {
        tmp *= mtx;
    }
    return tmp;
}
//------------------------------------------------------------------------------
/*!
 *  演算子群 (マトリクスとベクトル)
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Matrix4x4<T>::VectorType Matrix4x4<T>::operator*(const VectorType& v) const noexcept
{
    VectorType vec{};
    {
        vec.x = v.dot(getRow(0));
        vec.y = v.dot(getRow(1));
        vec.z = v.dot(getRow(2));
        vec.w = v.dot(getRow(3));
    }
    return vec;
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------