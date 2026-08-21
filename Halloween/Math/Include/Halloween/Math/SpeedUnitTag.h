//------------------------------------------------------------------------------
//! @file
//! @brief     スピードの単位を表すタグです。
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
 *  @brief km/h の単位を表すタグです。
 */
struct KilometerPerHourUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr KilometerPerHourUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief m/s の単位を表すタグです。
 */
struct MeterPerSecondUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr MeterPerSecondUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief cm/ sの単位を表すタグです。
 */
struct CentimeterPerSecondUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr CentimeterPerSecondUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
inline constexpr KilometerPerHourUnitTag    cKilometerPerHourUnit{};
inline constexpr MeterPerSecondUnitTag      cMeterPerSecondUnit{};
inline constexpr CentimeterPerSecondUnitTag cCentimeterPerSecondUnit{};
//------------------------------------------------------------------------------
/*!
 *  @}
 */
 //------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------