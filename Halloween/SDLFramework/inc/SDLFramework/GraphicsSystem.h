//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL グラフィックシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Renderer;
class Window;
//------------------------------------------------------------------------------
class GraphicsSystem final
{
    friend class Framework;

public:
    /*!
     *  @brief  コンストラクタです。
     */
    GraphicsSystem();

    /*!
     *  @brief  デストラクタです。
     */
    ~GraphicsSystem();

private:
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

private:
    std::unique_ptr<Renderer> mpRenderer = nullptr; //! レンダラー
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------