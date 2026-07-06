//------------------------------------------------------------------------------
/*! @file
 *  @brief      エイリアス定義
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// std
#include <cstddef>
#include <cstdint>
#include <cfloat>
//------------------------------------------------------------------------------
namespace halloween { inline namespace alias {
//------------------------------------------------------------------------------
/*!
 *  数値
 */
//------------------------------------------------------------------------------
using s8     = std::int8_t;
using s16    = std::int16_t;
using s32    = std::int32_t;
using s64    = std::int64_t;
using u8     = std::uint8_t;
using u16    = std::uint16_t;
using u32    = std::uint32_t;
using u64    = std::uint64_t;
using f32    = float;
using f64    = double;
using size_t = std::size_t;
//------------------------------------------------------------------------------
/*!
 *  キャスト
 */
//------------------------------------------------------------------------------
/*!
 *  @brief     s32 型にキャストします。
 *  @param[in] value キャストする値
 *  @return    キャストされた値を返します。
 */
template<typename T>
static inline constexpr s32 ToS32(T value) noexcept
{
    return static_cast<s32>(value);
}
//------------------------------------------------------------------------------
/*!
 *  @brief     u64 型にキャストします。
 *  @param[in] value キャストする値
 *  @return    キャストされた値を返します。
 */
template<typename T>
static inline constexpr u64 ToU64(T value) noexcept
{
    return static_cast<u64>(value);
}
//------------------------------------------------------------------------------
/*!
 *  @brief     f32 型にキャストします。
 *  @param[in] value キャストする値
 *  @return    キャストされた値を返します。
 */
template<typename T>
static inline constexpr f32 ToF32(T value) noexcept
{
    return static_cast<f32>(value);
}
//------------------------------------------------------------------------------
/*!
 *  @brief     f64 型にキャストします。
 *  @param[in] value キャストする値
 *  @return    キャストされた値を返します。
 */
template<typename T>
static inline constexpr f64 ToF64(T value) noexcept
{
    return static_cast<f64>(value);
}
//------------------------------------------------------------------------------
/*!
 *  @brief     size_t 型にキャストします。
 *  @param[in] value キャストする値
 *  @return    キャストされた値を返します。
 */
template<typename T>
static inline constexpr size_t ToSizeT(T value) noexcept
{
    return static_cast<size_t>(value);
}
//------------------------------------------------------------------------------
}} // namespace halloween::alias
//------------------------------------------------------------------------------