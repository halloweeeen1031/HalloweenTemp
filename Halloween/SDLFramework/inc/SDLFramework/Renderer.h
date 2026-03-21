//------------------------------------------------------------------------------
/*! @file
 *  @brief      レンダラー
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"
#include "SDLFramework/Rect.h"

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Window;
//------------------------------------------------------------------------------
class Renderer final
{
public:
    /*!
     *  @brief コンストラクタ
     */
    Renderer();

    /*!
     *  @brief デストラクタ
     */
    ~Renderer() noexcept;

public:
    /*!
     *  @brief     レンダラーを作成します。
     *  @param[in] 描画先ウインドウ
     *  @return    新規生成に成功した場合は true を返します。
     */
    bool create(Window* p_window);

    /*!
     *  @brief レンダラーを破棄します。
     */
    void destroy();

public:
    /*!
     *  @brief 描画をクリアします。
     *
     *  新しいフレームの描画を開始する前に呼び出してください。
     */
    void clear();

    /*!
     *  @brief バッファを入れ替えます。
     *
     *  画面を更新します。
     */
    void present();

public:
    /*!
     *  @brief     描画します。
     *  @param[in] rect  矩形
     *  @param[in] color 描画カラー
     */
    void draw(const Rectf& rect, const C4i& color);

private:
    /*!
     *  @brief レンダラークラスの実体です。
     */
    class Impl;

private:
    std::unique_ptr<Impl> mpImpl = nullptr; //! レンダラー
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------