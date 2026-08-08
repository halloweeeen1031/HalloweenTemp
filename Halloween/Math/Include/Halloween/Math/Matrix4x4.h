//------------------------------------------------------------------------------
/*! @file
 *  @brief     マトリクスを表すクラスです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// math
#include "Halloween/Math/Vector4.h"

// std
#include <cmath>
#include <concepts>
#include <optional>
//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @brief    マトリクスを表します。
 *  @details  行優先です。
              列ベクトルを使用して、4x4 のマトリクスを表します。
 *  @tparam T 浮動小数点数型です。
 */
template<std::floating_point T>
struct Matrix4x4 final
{
private:
    /*!
     *  @brief 自分自身の型です。
     */
    using Self = Matrix4x4;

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
     *  @brief   コンストラクタです。
     *  @details 単位マトリクスを初期値として設定します。
     */
    explicit constexpr Matrix4x4() noexcept = default;

    /*!
     *  @brief      コンストラクタです。
     *  @param [in] m_0_0_ 0 行 0 列の成分
     *  @param [in] m_0_1_ 0 行 1 列の成分
     *  @param [in] m_0_2_ 0 行 2 列の成分
     *  @param [in] m_0_3_ 0 行 3 列の成分
     *  @param [in] m_1_0_ 1 行 0 列の成分
     *  @param [in] m_1_1_ 1 行 1 列の成分
     *  @param [in] m_1_2_ 1 行 2 列の成分
     *  @param [in] m_1_3_ 1 行 3 列の成分
     *  @param [in] m_2_0_ 2 行 0 列の成分
     *  @param [in] m_2_1_ 2 行 1 列の成分
     *  @param [in] m_2_2_ 2 行 2 列の成分
     *  @param [in] m_2_3_ 2 行 3 列の成分
     *  @param [in] m_3_0_ 3 行 0 列の成分
     *  @param [in] m_3_1_ 3 行 1 列の成分
     *  @param [in] m_3_2_ 3 行 2 列の成分
     *  @param [in] m_3_3_ 3 行 3 列の成分
     */
    explicit constexpr Matrix4x4(ValueType m_0_0_, ValueType m_0_1_, ValueType m_0_2_, ValueType m_0_3_,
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

    /*!
     *  @brief      コンストラクタです。
     *  @param [in] row_0 0 行目の成分
     *  @param [in] row_1 1 行目の成分
     *  @param [in] row_2 2 行目の成分
     *  @param [in] row_3 3 行目の成分
     */
    explicit constexpr Matrix4x4(const RowType& row_0, const RowType& row_1, const RowType& row_2, const RowType& row_3) noexcept
        : Self(row_0.x, row_0.y, row_0.z, row_0.w,
               row_1.x, row_1.y, row_1.z, row_1.w,
               row_2.x, row_2.y, row_2.z, row_2.w,
               row_3.x, row_3.y, row_3.z, row_3.w)
    {}

public:
    /*!
     *  @brief          == 演算子です。
     *  @param [in] mtx 比較対象です。
     *  @return         等しい場合は true 、それ以外の場合は false を返します。
     */
    bool operator==(const Matrix4x4& mtx) const noexcept = default;

public:
    /*!
     *  @brief  逆マトリクスを取得します。
     *  @return 逆マトリクスが存在する場合はその値、それ以外の場合は nullopt を返します。
     */
    [[nodiscard]]
    constexpr std::optional<Matrix4x4> inverse() const noexcept
    {
        ValueType det = (m_0_0 * m_1_1 * m_2_2 * m_3_3)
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

    /*!
     *  @brief   転置マトリクスを取得します。
     *  @return  転置マトリクスを返します。
     *  @details 回転マトリクスは、転置マトリクスと逆マトリクスが同一になります。
     */
    [[nodiscard]]
    constexpr Matrix4x4 transpose() const noexcept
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

public:
    /*!
     *  @brief      *= 演算子です。
     *  @param [in] 乗算するマトリクスです。
     *  @return     乗算結果の自身の参照を返します。
     */
    constexpr Matrix4x4& operator*=(const Matrix4x4& mtx) noexcept
    {
        const auto tmp = *this;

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
        
        return *this;
    }

    /*!
     *  @brief      * 演算子です。
     *  @param [in] 乗算するマトリクスです。
     *  @return     乗算結果のマトリクスを返します。
     */
    [[nodiscard]]
    constexpr Matrix4x4 operator*(const Matrix4x4& mtx) const noexcept
    {
        Self tmp = *this;
        {
            tmp *= mtx;
        }
        return tmp;
    }

public:
    /*!
     *  @brief        * 演算子です。
     *  @param [in] v 乗算するベクトルです。
     *  @return       乗算結果のベクトルを返します。
     */
    [[nodiscard]]
    constexpr VectorType operator*(const VectorType& v) const noexcept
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

public:
    /*!
     *  @brief  単位マトリクスを取得します。
     *  @return 単位マトリクスを返します。
     */
    [[nodiscard]]
    static constexpr Matrix4x4 Identity() noexcept
    {
        // Matrix4x4 mtx{};
        // {
        //     mtx.m_0_0 = mtx.m_1_1 = mtx.m_2_2 = mtx.m_3_3 = static_cast<ValueType>(1);
        // }
        return {};
    }

public:
    /*!
     *  @brief        スケーリングマトリクスを取得します。
     *  @param [in] x X 軸のスケーリング値
     *  @param [in] y Y 軸のスケーリング値
     *  @param [in] z Z 軸のスケーリング値
     *  @return       スケーリングマトリクスを返します。
     */
    [[nodiscard]]
    static constexpr Matrix4x4 Scale(ValueType x, ValueType y, ValueType z) noexcept
    {
        Matrix4x4 mtx{};
        {
            // NOTE() デフォルトは単位マトリクスのため、必要な成分のみ設定する
            mtx.m_0_0 = x;
            mtx.m_1_1 = y;
            mtx.m_2_2 = z;
        }
        return mtx;
    }

public:
    /*!
     *  @brief          X 軸の回転マトリクスを取得します。
     *  @param [in] rad 回転角度 [rad]
     *  @return         X 軸の回転マトリクスを返します。
     */
    [[nodiscard]]
    static constexpr Matrix4x4 RotationX(ValueType rad) noexcept
    {
        const ValueType cos = std::cos(rad);
        const ValueType sin = std::sin(rad);

        Matrix4x4 mtx{};
        {
            // NOTE() デフォルトは単位マトリクスのため、必要な成分のみ設定する
            mtx.m_1_1 = cos;
            mtx.m_1_2 = -sin;
            mtx.m_2_1 = sin;
            mtx.m_2_2 = cos;
        }
        return mtx;
    }

    /*!
     *  @brief          Y 軸の回転マトリクスを取得します。
     *  @param [in] rad 回転角度 [rad]
     *  @return         Y 軸の回転マトリクスを返します。
     */
    [[nodiscard]]
    static constexpr Matrix4x4 RotationY(ValueType rad) noexcept
    {
        const ValueType cos = std::cos(rad);
        const ValueType sin = std::sin(rad);

        Matrix4x4 mtx{};
        {
            // NOTE() デフォルトは単位マトリクスのため、必要な成分のみ設定する
            mtx.m_0_0 = cos;
            mtx.m_0_2 = sin;
            mtx.m_2_0 = -sin;
            mtx.m_2_2 = cos;
        }
        return mtx;
    }

    /*!
     *  @brief          Z 軸の回転マトリクスを取得します。
     *  @param [in] rad 回転角度 [rad]
     *  @return         Z 軸の回転マトリクスを返します。
     */
    [[nodiscard]]
    static constexpr Matrix4x4 RotationZ(ValueType rad) noexcept
    {
        const ValueType cos = std::cos(rad);
        const ValueType sin = std::sin(rad);

        Matrix4x4 mtx{};
        {
            // NOTE() デフォルトは単位マトリクスのため、必要な成分のみ設定する
            mtx.m_0_0 = cos;
            mtx.m_0_1 = -sin;
            mtx.m_1_0 = sin;
            mtx.m_1_1 = cos;
        }
        return mtx;
    }

public:
    /*!
     *  @brief        平行移動マトリクスを取得します。
     *  @param [in] x X 軸に対する移動量
     *  @param [in] y Y 軸に対する移動量
     *  @param [in] z Z 軸に対する移動量
     *  @return       平行移動マトリクスを返します。
     */
    [[nodiscard]]
    static constexpr Matrix4x4 Translation(ValueType x, ValueType y, ValueType z) noexcept
    {
        Matrix4x4 mtx{};
        {
            // NOTE() デフォルトは単位マトリクスのため、必要な成分のみ設定する
            mtx.m_0_3 = x;
            mtx.m_1_3 = y;
            mtx.m_2_3 = z;
        }
        return mtx;
    }

public:
    ValueType m_0_0 = static_cast<ValueType>(1);  //!< 0 行 0 列の成分
    ValueType m_0_1 = static_cast<ValueType>(0);  //!< 0 行 1 列の成分
    ValueType m_0_2 = static_cast<ValueType>(0);  //!< 0 行 2 列の成分
    ValueType m_0_3 = static_cast<ValueType>(0);  //!< 0 行 3 列の成分

    ValueType m_1_0 = static_cast<ValueType>(0);  //!< 1 行 0 列の成分
    ValueType m_1_1 = static_cast<ValueType>(1);  //!< 1 行 1 列の成分
    ValueType m_1_2 = static_cast<ValueType>(0);  //!< 1 行 2 列の成分
    ValueType m_1_3 = static_cast<ValueType>(0);  //!< 1 行 3 列の成分

    ValueType m_2_0 = static_cast<ValueType>(0);  //!< 2 行 0 列の成分
    ValueType m_2_1 = static_cast<ValueType>(0);  //!< 2 行 1 列の成分
    ValueType m_2_2 = static_cast<ValueType>(1);  //!< 2 行 2 列の成分
    ValueType m_2_3 = static_cast<ValueType>(0);  //!< 2 行 3 列の成分

    ValueType m_3_0 = static_cast<ValueType>(0);  //!< 3 行 0 列の成分
    ValueType m_3_1 = static_cast<ValueType>(0);  //!< 3 行 1 列の成分
    ValueType m_3_2 = static_cast<ValueType>(0);  //!< 3 行 2 列の成分
    ValueType m_3_3 = static_cast<ValueType>(1);  //!< 3 行 3 列の成分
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