//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL グラフィックシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Handle.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class GraphicsSystem final
{
public:
    /*!
     *  @brief  コンストラクタです。
     */
    GraphicsSystem() = default;

    /*!
     *  @brief  デストラクタです。
     */
    ~GraphicsSystem() = default;

public:
    /*!
     *  @brief     レンダラーを作成します。
     *  @param[in] 描画先ウインドウのハンドル
     *  @return    成功した場合は true を返し、それ以外は false を返します。
     */
    bool createRenderer(Handle window_handle);

    /*!
     *  @brief  レンダラーを破棄します。
     */
    void destroyRenderer();

public:
    /*!
     *  @brief 描画をクリアします。
     *
     *  新しいフレームの描画を開始する前に呼び出してください。
     */
    void clear();

    /*!
     *  @brief  バッファを入れ替えます。
     *
     *  画面を更新します。
     */
    void present();

private:
    Handle mHandle = nullptr; //! レンダラーハンドル
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------