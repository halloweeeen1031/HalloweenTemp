//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL フレームワーク
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class GraphicsSystem;
class RendererComponent;
class Window;
//------------------------------------------------------------------------------
class Framework final
{
public:
    /*!
     *  @brief コンストラクタ
     */
    Framework();

    /*!
     *  @brief デストラクタ
     */
    ~Framework();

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
    std::unique_ptr<Window> mpWindow = nullptr; //! ウィンドウ

    bool mIsRunning = true; //! ゲームループが実行中かどうか

    // ゲームオブジェクト
    std::unique_ptr<RendererComponent> mpTopWall    = nullptr; //! 上の壁
    std::unique_ptr<RendererComponent> mpBottomWall = nullptr; //! 下の壁
    std::unique_ptr<RendererComponent> mpRightWall  = nullptr; //! 右の壁
    std::unique_ptr<RendererComponent> mpPaddle     = nullptr; //! パドル
    std::unique_ptr<RendererComponent> mpBall       = nullptr; //! ボール

    f32 mPaddleDir = 0.f; //! パドルの移動方向
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
