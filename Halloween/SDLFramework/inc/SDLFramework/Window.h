//------------------------------------------------------------------------------
/*! @file
 *  @brief      ウインドウ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Handle.h"
#include "SDLFramework/Vector2.h"

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Window final
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    Window();

    /*!
     *  @brief デストラクタです。
     */
    ~Window() noexcept;

public:
    /*!
     *  @brief  ウインドウのハンドルを取得します。
     *  @return ハンドルを返します。
     */
    Handle getHandle() const noexcept;

public:
    /*!
     *  @brief     ウインドウの作成します。
     *  @param[in] size  ウインドウサイズ
     *  @return    新規生成に成功した場合は true を返します。
     */
    bool create(const V2i& size);

    /*!
     *  @brief ウインドウを破棄します。
     */
    void destroy();

private:
    /*!
     *  @brief ウインドウクラスの実体です。
     */
    class Impl;

private:
    std::unique_ptr<Impl> mpImpl; //! ウインドウ
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------