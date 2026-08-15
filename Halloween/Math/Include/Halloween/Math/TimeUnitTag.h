//------------------------------------------------------------------------------
/*! @file
 *  @brief     時間の単位を表すタグです。
 *  @author    Halloween
 *  @copyright (C) Halloween
 */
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
 *  @brief 秒の単位を表すタグです。
 */
struct SecondUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr SecondUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief ミリ秒の単位を表すタグです。
 */
struct MilliSecondUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr MilliSecondUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief マイクロ秒の単位を表すタグです。
 */
struct MicroSecondUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr MicroSecondUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
/*!
 *  @brief ナノ秒の単位を表すタグです。
 */
struct NanoSecondUnitTag final
{
    /*!
     *  @brief コンストラクタです。
     */
    explicit constexpr NanoSecondUnitTag() noexcept = default;
};
//------------------------------------------------------------------------------
inline constexpr SecondUnitTag      cSecondUnitTag{};
inline constexpr MilliSecondUnitTag cMilliSecondUnitTag{};
inline constexpr MicroSecondUnitTag cMicroSecondUnitTag{};
inline constexpr NanoSecondUnitTag  cNanoSecondUnitTag{};
//------------------------------------------------------------------------------
/*! 
 *  @} 
 */
//------------------------------------------------------------------------------
} // namespace halloween::math
//------------------------------------------------------------------------------