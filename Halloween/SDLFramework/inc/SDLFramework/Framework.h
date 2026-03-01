//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL フレームワーク
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class GraphicsSystem;
class Window;
//------------------------------------------------------------------------------
//! ハンドル
using Handle = void*;
//------------------------------------------------------------------------------
class Framework final
{
public:
    /*!
     *  @brief  初期化します。
     *  @return 成功した場合は true を返し、それ以外は false を返します。
     */
    bool initialize();

    /*!
     *  @brief  ゲームループを実行します。
     */
    void runLoop();

    /*!
     *  @brief  終了します。
     */
    void shutdown();

private:
    /*!
     *  @bried  入力処理を行います。
     */
    void processInput_();

    /*!
     *  @brief  ゲーム更新を行います。
     */
    void updateGame_();

    /*!
     *  @brief  出力の生成を行います。
     */
    void generateOutput_();

private:
    Window*         mpWindow         = nullptr; //! ウィンドウ
    GraphicsSystem* mpGraphicsSystem = nullptr; //! グラフィックシステム

    bool mIsRunning = true; //! ゲームループが実行中かどうか
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
