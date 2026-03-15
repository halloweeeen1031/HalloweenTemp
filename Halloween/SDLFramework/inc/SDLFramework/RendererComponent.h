//------------------------------------------------------------------------------
/*! @file
 *  @brief      レンダラーコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Rect.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Renderer;
//------------------------------------------------------------------------------
class RendererComponent final
{
    //! エイリアス
    using Self = RendererComponent;

public:
    /*!
     *  @brief  コンストラクタです。
     */
    RendererComponent();

    /*!
     *  @brief  デストラクタです。
     */
    ~RendererComponent() noexcept;

public:
    /*!
     *  @brief  更新処理です。
     */
    void update();

public:
    /*!
     *  @brief  矩形を取得します。
     *  @return 矩形を返します。
     */
    const Rectf& getRect() const noexcept
    {
        return mRect;
    }

    /*!
     *  @brief     矩形を設定します。
     *  @param[in] rect 設定する矩形
     */
    void setRect(const Rectf& rect) noexcept
    {
        mRect = rect;
    }

private:
    /*!
     *  @brief     矩形を描画します。
     *  @param[in] p_renderer レンダラー
     */
    void drawRect_(const Renderer* p_renderer);

private:
    Rectf mRect{}; //! 描画する矩形
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------