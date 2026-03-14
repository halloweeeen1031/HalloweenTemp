//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL グラフィックシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/GraphicsSystem.h"

// framework
#include "SDLFramework/DebugMacroDefine.h"
#include "SDLFramework/Renderer.h"
#include "SDLFramework/Window.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
GraphicsSystem::GraphicsSystem()
    : mpRenderer(std::make_unique<Renderer>())
{
    mRequestedDrawCmds.reserve(cMaxRequestNum);
}
//------------------------------------------------------------------------------
GraphicsSystem::~GraphicsSystem()
{
}
//------------------------------------------------------------------------------
/*!
 *  初期化 / 終了
 */
//------------------------------------------------------------------------------
bool GraphicsSystem::initialize(Window* p_window)
{
    return mpRenderer->create(p_window);
}
//------------------------------------------------------------------------------
void GraphicsSystem::finalize()
{
    mpRenderer->destroy();
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
void GraphicsSystem::update()
{
    mpRenderer->clear();

    // 登録されたコマンドを実行
    for ( auto&& draw_cmd : mRequestedDrawCmds )
    {
        draw_cmd(mpRenderer.get());
    }
    mRequestedDrawCmds.clear();

    mpRenderer->present();
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
bool GraphicsSystem::registerDraw(DrawCommand cmd, const Passkey<RendererComponent>) noexcept
{
    if ( isDrawRequestFull_() )
    {
        FW_LOG_ERROR("リクエストされた描画コマンドがいっぱいです。");
        return false;
    }

    // コマンドを登録
    mRequestedDrawCmds.emplace_back(cmd);

    return true;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
bool GraphicsSystem::isDrawRequestFull_() const noexcept
{
    const auto requested_cnt   = mRequestedDrawCmds.size();     // 現在のリクエスト数
    const auto max_request_cnt = mRequestedDrawCmds.capacity(); // リクエストの最大数
    const bool is_full         = requested_cnt >= max_request_cnt;
    return is_full;
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------