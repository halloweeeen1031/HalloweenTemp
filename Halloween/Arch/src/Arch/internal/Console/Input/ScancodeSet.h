//------------------------------------------------------------------------------
/*! @file
 *  @brief      スキャンコードセット
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
 //------------------------------------------------------------------------------

// arch
#include "Core/Config.h"
#include "Input/KeyCode.h"

// std
#include <array>
#include <unordered_set>
//------------------------------------------------------------------------------
#if HW_FEATURE_CONSOLE
//------------------------------------------------------------------------------
// arch
#include "Scancode.h"
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!
 *  @brief スキャンコードのセット型です。
 */
using ScancodeSet = std::unordered_set<Scancode>;
//------------------------------------------------------------------------------
/*!
 *  @brief キーコードに対応するスキャンコードのテーブルです。
 */
inline static const std::array<ScancodeSet, ToSizeT(EKeyCode::Count)> cScancodeTable{
    ScancodeSet{ Scancode::Enter },             //! Enter キー
    ScancodeSet{ Scancode::Escape },            //! Esc キー
    ScancodeSet{ Scancode::W, Scancode::Up },   //! 上 キー
    ScancodeSet{ Scancode::S, Scancode::Down }, //! 下 キー
    ScancodeSet{ Scancode::A, Scancode::Left }, //! 左 キー
    ScancodeSet{ Scancode::D, Scancode::Right } //! 右 キー
};
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------
#endif // HW_FEATURE_CONSOLE
//------------------------------------------------------------------------------