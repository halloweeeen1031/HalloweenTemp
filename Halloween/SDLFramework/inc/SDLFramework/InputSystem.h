//------------------------------------------------------------------------------
/*! @file
 *  @brief      入力システム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/KeyCode.h"
#include "SDLFramework/Singleton.h"

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class InputSystem final
{
    H_SINGLETON(InputSystem);

public:
    /*!
     *  @brief     初期化処理です。
     *  @return    成功した場合は true を返します。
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
     *  @brief     指定キーが押されているか取得します。
     *  @param[in] key_code キーコード
     *  @return    押されている場合は true を返します。
     */
    bool isPressed(EKeyCode key_code) const noexcept;

private:
    /*!
     *  @brief 入力システムの実装クラスです。
     */
    class Impl;

private:
    std::unique_ptr<Impl> mpImpl = nullptr; //! 入力システム
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------