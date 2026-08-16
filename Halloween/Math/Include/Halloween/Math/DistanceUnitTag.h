//------------------------------------------------------------------------------
//! @file
//! @brief     距離の単位を表すタグです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

//------------------------------------------------------------------------------
namespace halloween::math {
//------------------------------------------------------------------------------
/*!
 *  @addtogroup MathTags タグ
 *  @{
 */
 //------------------------------------------------------------------------------
 /*!
  *  @brief キロメートルの単位を表すタグです。
  */
struct KilometerUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr KilometerUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief メートルの単位を表すタグです。
 */
struct MeterUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr MeterUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief センチメートルの単位を表すタグです。
 */
struct CentimeterUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr CentimeterUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
inline constexpr KilometerUnitTag  cKilometerUnitTag{};
inline constexpr MeterUnitTag      cMeterUnitTag{};
inline constexpr CentimeterUnitTag cCentimeterUnitTag{};
//------------------------------------------------------------------------------
/*!
 *  @}
 */
 //------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------