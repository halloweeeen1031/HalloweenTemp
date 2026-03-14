//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL グラフィックシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Passkey.h"
#include "SDLFramework/Singleton.h"

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Renderer;
class RendererComponent;
class Window;
//------------------------------------------------------------------------------
class GraphicsSystem final
{
    H_SINGLETON(GraphicsSystem);

public:
    /*!
     *  @brief     初期化処理です。
     *  @param[in] p_window 描画先ウインドウ
     *  @return    成功した場合は true を返し、それ以外は false を返します。
     */
    bool initialize(Window* p_window);

    /*!
     *  @brief  終了処理です。
     */
    void finalize();

    /*!
     *  @brief  更新処理です。
     */
    void update();

public:
    /*!
     *  @brief  レンダラーを取得します。
     *  @return レンダラーを返します。
     */
    Renderer* getRenderer(PassKey<RendererComponent>) const noexcept;

private:
    std::unique_ptr<Renderer> mpRenderer = nullptr; //! レンダラー
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------