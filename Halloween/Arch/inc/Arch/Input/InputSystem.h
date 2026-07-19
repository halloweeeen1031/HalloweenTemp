//------------------------------------------------------------------------------
/*! @file
 *  @brief      入力システム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Attribute.h"
#include "Input/KeyCode.h"

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class InputSystem final
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit InputSystem();

    /*!
     *  @brief デストラクタです。
     */
    ~InputSystem() noexcept;

public:
    /*!
     *  @brief  初期化処理です。
     *  @return 成功した場合は true 、それ以外の場合は false を返します。
     */
    bool initialize();

    /*!
     *  @brief 更新処理です。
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
     *  @return    入力が開始された場合は true を返します。
     */
    HW_NODISCARD bool isPressed(EKeyCode key_code) const noexcept;

    /*!
     *  @brief     指定キーが押されているか取得します。
     *  @param[in] key_code キーコード
     *  @return    入力が継続している場合は true を返します。
     */
    HW_NODISCARD bool isHold(EKeyCode key_code) const noexcept;

    /*!
     *  @brief     指定キーが押されているか取得します。
     *  @param[in] key_code キーコード
     *  @return    入力を終了した場合は true を返します。
     */
    HW_NODISCARD bool isReleased(EKeyCode key_code) const noexcept;

private:
    /*!
     *  @brief 入力システムの実装クラスです。
     */
    class Impl;

private:
    std::unique_ptr<Impl> mImpl = nullptr; //! 入力システムの実体
};
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------