//------------------------------------------------------------------------------
/*! @file
 *  @brief      レンダラーコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/IComponent.h"
#include "SDLFramework/Rect.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Renderer;
//------------------------------------------------------------------------------
class RendererComponent final : public IComponent
{
    //! エイリアス
    using Super = IComponent;
    using Self  = RendererComponent;

public:
    /*!
     *  @brief      コンストラクタです。
     *  @param[out] p_actor コンポーネントを持つアクター
     */
    RendererComponent(Actor* p_actor);

    /*!
     *  @brief デストラクタです。
     */
    virtual ~RendererComponent() noexcept;

public:
    /*!
     *  @brief 更新処理です。
     */
    virtual void update() override final;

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
     *  @param[in] rect 矩形
     */
    void setRect(const Rectf& rect) noexcept
    {
        mRect = rect;
    }

private:
    /*!
     *  @brief      矩形を描画します。
     *  @param[out] p_renderer レンダラー
     */
    void draw_(Renderer* p_renderer);

private:
    Rectf mRect{}; //! 描画する矩形
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------