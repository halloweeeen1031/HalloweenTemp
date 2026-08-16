//------------------------------------------------------------------------------
//! @file
//! @brief     位置、回転、スケールを扱うクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Transform.h"
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  行列計算群
 */
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Transform<T>::MatrixType Transform<T>::local() const noexcept
{
    // NOTE() S -> Rz -> Rx -> Ry -> T の順番で適用されます。
    MatrixType mtx = MatrixType::Identity();
    {
        mtx *= MatrixType::Translation(translation.x, translation.y, translation.z);

        mtx *= MatrixType::RotationY(rotation.y);
        mtx *= MatrixType::RotationX(rotation.x);
        mtx *= MatrixType::RotationZ(rotation.z);

        mtx *= MatrixType::Scale(scale.x, scale.y, scale.z);
    }
    return mtx;
}
//------------------------------------------------------------------------------
template<std::floating_point T>
constexpr Transform<T>::MatrixType Transform<T>::view() const noexcept
{
    MatrixType mtx = local();
    
    if (const auto v = mtx.inverse();)
    {
        return *v;
    }

    return MatrixType::Identity();
}
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------