//------------------------------------------------------------------------------
/*! @file
 *  @brief      グラフィックシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"
#include "SDLFramework/Passkey.h"
#include "SDLFramework/Singleton.h"

// std
#include <functional>
#include <memory>
#include <vector>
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
     *  @brief 描画コマンドの型です。
     */
    using DrawCommand = std::function<void(const Renderer*)>;

public:
    /*!
     *  @brief     初期化処理です。
     *  @param[in] p_window 描画先ウインドウ
     *  @return    成功した場合は true を返します。
     */
    bool initialize(Window* p_window);

    /*!
     *  @brief 終了処理です。
     */
    void finalize();

    /*!
     *  @brief 更新処理です。
     */
    void update();

public:
    /*!
     *  @brief     描画をリクエストします。
     *  @param[in] cmd 登録するコマンド
     *  @param[in]     パスキー
     *  @return    リクエストに成功した場合は true を返します。
     */
    bool registerDraw(DrawCommand cmd, const Passkey<RendererComponent>) noexcept;

private:
    //! 登録可能な描画リクエストの最大数
    static constexpr s32 cMaxRequestNum = 256;

private:
    /*!
     *  @brief  描画リクエストがいっぱいか取得します。
     *  @return リクエストがいっぱいな場合は true を返します。
     */
    bool isDrawRequestFull_() const noexcept;

private:
    std::unique_ptr<Renderer> mpRenderer = nullptr; //! レンダラー

    //! リクエスト済みの描画コマンド
    std::vector<DrawCommand> mRequestedDrawCmds{};
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------