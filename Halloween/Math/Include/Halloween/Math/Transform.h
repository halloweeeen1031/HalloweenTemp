//------------------------------------------------------------------------------
//! @file
//! @brief     位置、回転、スケールを扱うクラスです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/MacroDefine.h"
#include "Halloween/Math/Matrix4x4.h"
#include "Halloween/Math/Vector4.h"
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief 位置、回転、スケールを扱います。
 * 
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
class Transform final
{
public:
    /*!
     *  @brief ベクトルの型です。
     * 
     *  @todo Vector3 に変更する。
     */
    using VectorType = Vector4<T>;

    /*!
     *  @brief 行列の型です。
     */
    using MatrixType = Matrix4x4<T>;

public:
    /*!
     *  @brief  自身の行列を計算します。
     *  
     *  ローカル座標系です。
     * 
     *  @return 計算結果のマトリクスを返します。
     */
    HW_NODISCARD constexpr MatrixType local() const noexcept;

    /*!
    *  @brief 自身の行列を計算します。
    * 
    *  ビュー座標系です。
    * 
    *  @return 計算結果のマトリクスを返します。
    */
    HW_NODISCARD constexpr MatrixType view() const noexcept;

public:
    VectorType translation{}; //!< 位置です。
    VectorType rotation{};    //!< 回転です。
    VectorType scale{};       //!< スケールです。
};
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------
#include "Halloween/Math/Transform.hpp"