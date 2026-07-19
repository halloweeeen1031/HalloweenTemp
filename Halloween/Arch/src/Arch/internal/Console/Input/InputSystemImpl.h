//------------------------------------------------------------------------------
/*! @file
 *  @brief      コンソール入力システム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Alias.h"
#include "Core/Config.h"
#include "Input/InputAction.h"
#include "Input/InputSystem.h"
#include "Input/KeyCode.h"

// std
#include <array>
//------------------------------------------------------------------------------
#if HW_FEATURE_CONSOLE
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class InputSystem::Impl final
{
public:
    /*!
     *  @brief  初期化処理です。
     *  @return 成功した場合は true 、それ以外の場合は false を返します。
     */
    bool initialize();

    /*!
     *  @brief キーの状態を更新します。
     */
    void update();

    /*!
     *  @brief 終了処理です。
     */
    void finalize();

public:
    /*!
     *  @brief     指定キーが押されたか取得します。
     *  @param[in] key_code キーコード
     *  @return    入力が開始された場合は true 、それ以外の場合は false を返します。
     */
    bool isPressed(EKeyCode key_code) const noexcept;

    /*!
     *  @brief     指定キーが押されているか取得します。
     *  @param[in] key_code キーコード
     *  @return    入力が継続している場合は true 、それ以外の場合は false を返します。
     */
    bool isHold(EKeyCode key_code) const noexcept;

    /*!
     *  @brief     指定キーが押されているか取得します。
     *  @param[in] key_code キーコード
     *  @return    入力を終了した場合は true 、それ以外の場合は false を返します。
     */
    bool isReleased(EKeyCode key_code) const noexcept;

private:
    /*!
     *  @brief 入力アクションのテーブル型です。
     */
    using InputActionTable = std::array<InputAction, ToSizeT(EKeyCode::Count)>;

private:
    /*!
     *  @brief     指定キーコードの入力アクションを取得します。
     *  @param[in] key_code キーコード
     *  @return    指定キーコードに紐づく入力アクションのポインタを返します。
     */
    InputAction* getAction_(EKeyCode key_code) noexcept;

    /*!
     *  @brief     入力アクションを取得します。( const 版 )
     *  @param[in] key_code キーコード
     *  @return    指定キーコードに紐づく入力アクションのポインタを返します。
     */
    const InputAction* getAction_(EKeyCode key_code) const noexcept;

private:
    InputActionTable mActionTable{}; //! アクションテーブル
};
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------
#endif // HW_FEATURE_CONSOLE
//------------------------------------------------------------------------------