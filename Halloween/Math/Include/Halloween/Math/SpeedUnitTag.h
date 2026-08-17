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
 *  @brief キロメートル / 時間の単位を表すタグです。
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
 *  @brief メートル / 秒の単位を表すタグです。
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
 *  @brief センチメートル / 分の単位を表すタグです。
 */
struct CentimeterPerMinuteUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr CentimeterPerMinuteUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
inline constexpr KilometerPerHourUnitTag    cKilometerPerHourUnitTag{};
inline constexpr MeterPerSecondUnitTag      cMeterPerSecondUnitTag{};
inline constexpr CentimeterPerMinuteUnitTag cCentimeterPerMinuteUnitTag{};
//------------------------------------------------------------------------------
/*!
 *  @}
 */
 //------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------