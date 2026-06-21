//------------------------------------------------------------------------------
/*! @file
 *  @brief      マクロ定義
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  @brief     静的クラスを定義するためのマクロです。
 *  @param[in] class_name クラス名
 */
#define HW_STATIC_CLASS(class_name) \
private: \
    class_name() = delete; \
    ~class_name() = delete;
//------------------------------------------------------------------------------
/*!
 *  @brief     コピーを禁止にするためのマクロです。
 *  @param[in] class_name クラス名
 */
#define HW_NOCOPYABLE(class_name) \
private: \
    class_name(const class_name&) = delete; \
    class_name& operator=(const class_name&) = delete
//------------------------------------------------------------------------------
/*!
 *  @brief     ムーブを禁止にするためのマクロです。
 *  @param[in] class_name クラス名
 */
#define HW_NOMOVABLE(class_name) \
private: \
    class_name(class_name&&) = delete; \
    class_name& operator=(class_name&&) = delete
//------------------------------------------------------------------------------
} // namespace halloween
//------------------------------------------------------------------------------