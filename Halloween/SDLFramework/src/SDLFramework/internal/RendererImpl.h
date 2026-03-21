//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL レンダラー
 * 
 *  NOTE() 暫定で矩形を描画する
 * 
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"
#include "SDLFramework/Config.h"
#include "SDLFramework/Rect.h"
#include "SDLFramework/Renderer.h"
#include "SDLFramework/Vector2.h"
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
class SDL_Renderer;
class SDL_FRect;
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Window;
//------------------------------------------------------------------------------
class Renderer::Impl final
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    Impl() = default;

    /*!
     *  @brief デストラクタです。
     */
    ~Impl() noexcept;

public:
    /*!
     *  @brief  レンダラーが有効か取得します。
     *  @return 有効な場合は true を返します。
     */
    bool isValid() const noexcept
    {
        const bool is_valid = mpRenderer != nullptr;
        return is_valid;
    }

public:
    /*!
     *  @brief     レンダラーを作成します。
     *  @param[in] 描画先ウインドウ
     *  @return    新規生成に成功した場合は true を返します。
     */
    bool create(Window* p_window);

    /*!
     *  @brief 
     レンダラーを破棄します。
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
     *  @brief     矩形を描画します。
     *  @param[in] rect  矩形
     *  @param[in] color 描画カラー
     */
    void draw(const Rectf& rect, const C4i& color);

private:
    /*!
     *  @brief  描画先のウインドウサイズを取得します。
     *  @return ウインドウのサイズを返します。
     */
    V2f getWindowSize_() const;

    /*!
     *  @brief      矩形を SDL ライブラリの矩形に変換します。
     *  @param[in]  src 変換元の矩形
     *  @param[out] dst 変換先の矩形
     */
    bool convert(const Rectf& src, SDL_FRect* dst) const;

private:
    SDL_Renderer* mpRenderer = nullptr; //! レンダラー
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------