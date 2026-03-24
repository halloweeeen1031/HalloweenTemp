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