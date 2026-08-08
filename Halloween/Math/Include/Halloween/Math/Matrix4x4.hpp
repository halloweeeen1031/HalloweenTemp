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
constexpr Matrix4x4<T> Matrix4x4<T>::Scale(ValueType x, ValueType y, ValueType z) noexcept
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
constexpr Matrix4x4<T> Matrix4x4<T>::RotationX(ValueType rad) noexcept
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
constexpr Matrix4x4<T> Matrix4x4<T>::RotationY(ValueType rad) noexcept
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
constexpr Matrix4x4<T> Matrix4x4<T>::RotationZ(ValueType rad) noexcept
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
constexpr Matrix4x4<T> Matrix4x4<T>::Translation(ValueType x, ValueType y, ValueType z) noexcept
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
constexpr Matrix4x4<T>::Matrix4x4(ValueType m_0_0_, ValueType m_0_1_, ValueType m_0_2_, ValueType m_0_3_,
                                  ValueType m_1_0_, ValueType m_1_1_, ValueType m_1_2_, ValueType m_1_3_, 
                                  ValueType m_2_0_, ValueType m_2_1_, ValueType m_2_2_, ValueType m_2_3_, 
                                  ValueType m_3_0_, ValueType m_3_1_, ValueType m_3_2_, ValueType m_3_3_) noexcept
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
 *  マトリクス操作群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr std::optional<Matrix4x4<T>> Matrix4x4<T>::inverse() const noexcept
{
    ValueType det = 0.f;
    {
        det = (m_0_0 * m_1_1 * m_2_2 * m_3_3)
            + (m_0_0 * m_1_2 * m_2_3 * m_3_1)
            + (m_0_0 * m_1_3 * m_2_1 * m_3_2)

            + (m_0_1 * m_1_0 * m_2_3 * m_3_2)
            + (m_0_1 * m_1_2 * m_2_0 * m_3_3)
            + (m_0_1 * m_1_3 * m_2_2 * m_3_0)

            + (m_0_2 * m_1_0 * m_2_1 * m_3_3)
            + (m_0_2 * m_1_1 * m_2_3 * m_3_0)
            + (m_0_2 * m_1_3 * m_2_0 * m_3_1)

            + (m_0_3 * m_1_0 * m_2_2 * m_3_1)
            + (m_0_3 * m_1_1 * m_2_0 * m_3_2)
            + (m_0_3 * m_1_2 * m_2_1 * m_3_0)

            - (m_0_0 * m_1_1 * m_2_3 * m_3_2)
            - (m_0_0 * m_1_2 * m_2_1 * m_3_3)
            - (m_0_0 * m_1_3 * m_2_2 * m_3_1)

            - (m_0_1 * m_1_0 * m_2_2 * m_3_3)
            - (m_0_1 * m_1_2 * m_2_3 * m_3_0)
            - (m_0_1 * m_1_3 * m_2_0 * m_3_2)

            - (m_0_2 * m_1_0 * m_2_3 * m_3_1)
            - (m_0_2 * m_1_1 * m_2_0 * m_3_3)
            - (m_0_2 * m_1_3 * m_2_1 * m_3_0)

            - (m_0_3 * m_1_0 * m_2_1 * m_3_2)
            - (m_0_3 * m_1_1 * m_2_2 * m_3_0)
            - (m_0_3 * m_1_2 * m_2_0 * m_3_1);
    }

    if (det == static_cast<ValueType>(0))
    {
        return std::nullopt;
    }

    // 計算速度の向上のため、逆数に変換する
    det = static_cast<ValueType>(1) / det;

    Matrix4x4 mtx{};
    {
        mtx.m_0_0 = (m_1_1 * m_2_2 * m_3_3) 
            + (m_1_2 * m_2_3 * m_3_1) 
            + (m_1_3 * m_2_1 * m_3_2)
            - (m_1_1 * m_2_3 * m_3_2)
            - (m_1_2 * m_2_1 * m_3_3) 
            - (m_1_3 * m_2_2 * m_3_1);
        mtx.m_0_0 *= det;

        mtx.m_0_1 = (m_0_1 * m_2_3 * m_3_2) 
            + (m_0_2 * m_2_1 * m_3_3) 
            + (m_0_3 * m_2_2 * m_3_1)
            - (m_0_1 * m_2_2 * m_3_3) 
            - (m_0_2 * m_2_3 * m_3_1) 
            - (m_0_3 * m_2_1 * m_3_2);
        mtx.m_0_1 *= det;

        mtx.m_0_2 = (m_0_1 * m_1_2 * m_3_3) 
            + (m_0_2 * m_1_3 * m_3_1) 
            + (m_0_3 * m_1_1 * m_3_2)
            - (m_0_1 * m_1_3 * m_3_2) 
            - (m_0_2 * m_1_1 * m_3_3) 
            - (m_0_3 * m_1_2 * m_3_1);
        mtx.m_0_2 *= det;

        mtx.m_0_3 = (m_0_1 * m_1_3 * m_2_2) 
            + (m_0_2 * m_1_1 * m_2_3) 
            + (m_0_3 * m_1_2 * m_2_1)
            - (m_0_1 * m_1_2 * m_2_3) 
            - (m_0_2 * m_1_3 * m_2_1) 
            - (m_0_3 * m_1_1 * m_2_2);
        mtx.m_0_3 *= det;
    }
    {
        mtx.m_1_0 = (m_1_0 * m_2_3 * m_3_2) 
            + (m_1_2 * m_2_0 * m_3_3) 
            + (m_1_3 * m_2_2 * m_3_0)
            - (m_1_0 * m_2_2 * m_3_3) 
            - (m_1_2 * m_2_3 * m_3_0) 
            - (m_1_3 * m_2_0 * m_3_2);
        mtx.m_1_0 *= det;

        mtx.m_1_1 = (m_0_0 * m_2_2 * m_3_3) 
            + (m_0_2 * m_2_3 * m_3_0) 
            + (m_0_3 * m_2_0 * m_3_2)
            - (m_0_0 * m_2_3 * m_3_2) 
            - (m_0_2 * m_2_0 * m_3_3) 
            - (m_0_3 * m_2_2 * m_3_0);
        mtx.m_1_1 *= det;

        mtx.m_1_2 = (m_0_0 * m_1_3 * m_3_2) 
            + (m_0_2 * m_1_0 * m_3_3) 
            + (m_0_3 * m_1_2 * m_3_0)
            - (m_0_0 * m_1_2 * m_3_3) 
            - (m_0_2 * m_1_3 * m_3_0) 
            - (m_0_3 * m_1_0 * m_3_2);
        mtx.m_1_2 *= det;

        mtx.m_1_3 = (m_0_0 * m_1_2 * m_2_3) 
            + (m_0_2 * m_1_3 * m_2_0) 
            + (m_0_3 * m_1_0 * m_2_2)
            - (m_0_0 * m_1_3 * m_2_2) 
            - (m_0_2 * m_1_0 * m_2_3) 
            - (m_0_3 * m_1_2 * m_2_0);
        mtx.m_1_3 *= det;
    }
    {
        mtx.m_2_0 = (m_1_0 * m_2_1 * m_3_3) 
            + (m_1_1 * m_2_3 * m_3_0) 
            + (m_1_3 * m_2_0 * m_3_1) 
            - (m_1_0 * m_2_3 * m_3_1) 
            - (m_1_1 * m_2_0 * m_3_3) 
            - (m_1_3 * m_2_1 * m_3_0);
        mtx.m_2_0 *= det;

        mtx.m_2_1 = (m_0_0 * m_2_3 * m_3_1) 
            + (m_0_1 * m_2_0 * m_3_3) 
            + (m_0_3 * m_2_1 * m_3_0)
            - (m_0_0 * m_2_1 * m_3_3) 
            - (m_0_1 * m_2_3 * m_3_0) 
            - (m_0_3 * m_2_0 * m_3_1);
        mtx.m_2_1 *= det;

        mtx.m_2_2 = (m_0_0 * m_1_1 * m_3_3)
            + (m_0_1 * m_1_3 * m_3_0)
            + (m_0_3 * m_1_0 * m_3_1)
            - (m_0_0 * m_1_3 * m_3_1)
            - (m_0_1 * m_1_0 * m_3_3)
            - (m_0_3 * m_1_1 * m_3_0);
        mtx.m_2_2 *= det;

        mtx.m_2_3 = (m_0_0 * m_1_3 * m_2_1)
            + (m_0_1 * m_1_0 * m_2_3)
            + (m_0_3 * m_1_1 * m_2_0)
            - (m_0_0 * m_1_1 * m_2_3)
            - (m_0_1 * m_1_3 * m_2_0)
            - (m_0_3 * m_1_0 * m_2_1);
        mtx.m_2_3 *= det;
    }
    {
        mtx.m_3_0 = (m_1_0 * m_2_2 * m_3_1) 
            + (m_1_1 * m_2_0 * m_3_2) 
            + (m_1_2 * m_2_1 * m_3_0) 
            - (m_1_0 * m_2_1 * m_3_2) 
            - (m_1_1 * m_2_2 * m_3_0) 
            - (m_1_2 * m_2_0 * m_3_1);
        mtx.m_3_0 *= det;

        mtx.m_3_1 = (m_0_0 * m_2_1 * m_3_2)
            + (m_0_1 * m_2_2 * m_3_0)
            + (m_0_2 * m_2_0 * m_3_1)
            - (m_0_0 * m_2_2 * m_3_1)
            - (m_0_1 * m_2_0 * m_3_2)
            - (m_0_2 * m_2_1 * m_3_0);
        mtx.m_3_1 *= det;

        mtx.m_3_2 = (m_0_0 * m_1_2 * m_3_1)
            + (m_0_1 * m_1_0 * m_3_2)
            + (m_0_2 * m_1_1 * m_3_0)
            - (m_0_0 * m_1_1 * m_3_2)
            - (m_0_1 * m_1_2 * m_3_0)
            - (m_0_2 * m_1_0 * m_3_1);
        mtx.m_3_2 *= det;

        mtx.m_3_3 = (m_0_0 * m_1_1 * m_2_2)
            + (m_0_1 * m_1_2 * m_2_0)
            + (m_0_2 * m_1_0 * m_2_1)
            - (m_0_0 * m_1_2 * m_2_1)
            - (m_0_1 * m_1_0 * m_2_2)
            - (m_0_2 * m_1_1 * m_2_0);
        mtx.m_3_3 *= det;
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
    const Self tmp = (*this);

    m_0_0 = (tmp.m_0_0 * mtx.m_0_0) + (tmp.m_0_1 * mtx.m_1_0) + (tmp.m_0_2 * mtx.m_2_0) + (tmp.m_0_3 * mtx.m_3_0);
    m_0_1 = (tmp.m_0_0 * mtx.m_0_1) + (tmp.m_0_1 * mtx.m_1_1) + (tmp.m_0_2 * mtx.m_2_1) + (tmp.m_0_3 * mtx.m_3_1);
    m_0_2 = (tmp.m_0_0 * mtx.m_0_2) + (tmp.m_0_1 * mtx.m_1_2) + (tmp.m_0_2 * mtx.m_2_2) + (tmp.m_0_3 * mtx.m_3_2);
    m_0_3 = (tmp.m_0_0 * mtx.m_0_3) + (tmp.m_0_1 * mtx.m_1_3) + (tmp.m_0_2 * mtx.m_2_3) + (tmp.m_0_3 * mtx.m_3_3);

    m_1_0 = (tmp.m_1_0 * mtx.m_0_0) + (tmp.m_1_1 * mtx.m_1_0) + (tmp.m_1_2 * mtx.m_2_0) + (tmp.m_1_3 * mtx.m_3_0);
    m_1_1 = (tmp.m_1_0 * mtx.m_0_1) + (tmp.m_1_1 * mtx.m_1_1) + (tmp.m_1_2 * mtx.m_2_1) + (tmp.m_1_3 * mtx.m_3_1);
    m_1_2 = (tmp.m_1_0 * mtx.m_0_2) + (tmp.m_1_1 * mtx.m_1_2) + (tmp.m_1_2 * mtx.m_2_2) + (tmp.m_1_3 * mtx.m_3_2);
    m_1_3 = (tmp.m_1_0 * mtx.m_0_3) + (tmp.m_1_1 * mtx.m_1_3) + (tmp.m_1_2 * mtx.m_2_3) + (tmp.m_1_3 * mtx.m_3_3);

    m_2_0 = (tmp.m_2_0 * mtx.m_0_0) + (tmp.m_2_1 * mtx.m_1_0) + (tmp.m_2_2 * mtx.m_2_0) + (tmp.m_2_3 * mtx.m_3_0);
    m_2_1 = (tmp.m_2_0 * mtx.m_0_1) + (tmp.m_2_1 * mtx.m_1_1) + (tmp.m_2_2 * mtx.m_2_1) + (tmp.m_2_3 * mtx.m_3_1);
    m_2_2 = (tmp.m_2_0 * mtx.m_0_2) + (tmp.m_2_1 * mtx.m_1_2) + (tmp.m_2_2 * mtx.m_2_2) + (tmp.m_2_3 * mtx.m_3_2);
    m_2_3 = (tmp.m_2_0 * mtx.m_0_3) + (tmp.m_2_1 * mtx.m_1_3) + (tmp.m_2_2 * mtx.m_2_3) + (tmp.m_2_3 * mtx.m_3_3);

    m_3_0 = (tmp.m_3_0 * mtx.m_0_0) + (tmp.m_3_1 * mtx.m_1_0) + (tmp.m_3_2 * mtx.m_2_0) + (tmp.m_3_3 * mtx.m_3_0);
    m_3_1 = (tmp.m_3_0 * mtx.m_0_1) + (tmp.m_3_1 * mtx.m_1_1) + (tmp.m_3_2 * mtx.m_2_1) + (tmp.m_3_3 * mtx.m_3_1);
    m_3_2 = (tmp.m_3_0 * mtx.m_0_2) + (tmp.m_3_1 * mtx.m_1_2) + (tmp.m_3_2 * mtx.m_2_2) + (tmp.m_3_3 * mtx.m_3_2);
    m_3_3 = (tmp.m_3_0 * mtx.m_0_3) + (tmp.m_3_1 * mtx.m_1_3) + (tmp.m_3_2 * mtx.m_2_3) + (tmp.m_3_3 * mtx.m_3_3);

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
        vec.x = (v.x * m_0_0) + (v.y * m_0_1) + (v.z * m_0_2) + (v.w * m_0_3);
        vec.y = (v.x * m_1_0) + (v.y * m_1_1) + (v.z * m_1_2) + (v.w * m_1_3);
        vec.z = (v.x * m_2_0) + (v.y * m_2_1) + (v.z * m_2_2) + (v.w * m_2_3);
        vec.w = (v.x * m_3_0) + (v.y * m_3_1) + (v.z * m_3_2) + (v.w * m_3_3);
    };
    return vec;
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------