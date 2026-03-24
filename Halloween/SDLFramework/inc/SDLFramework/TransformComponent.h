//------------------------------------------------------------------------------
/*! @file
 *  @brief      位置やスケールを制御するコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/IComponent.h"
#include "SDLFramework/Vector2.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class TransformComponent final : public IComponent
{
    //! エイリアス
    using Super = IComponent;
    using Self = TransformComponent;

public:
    /*!
     *  @brief      コンストラクタです。
     *  @param[out] p_actor コンポーネントを持つアクター
     */
    explicit TransformComponent(Actor* p_actor);

    /*!
     *  @brief デストラクタです。
     */
    virtual ~TransformComponent() noexcept;

public:
    /*!
     *  @brief  更新処理です。
     */
    virtual void update() override;

public:
    /*!
     *  @brief  表示位置を取得します。
     *  @return 現在の表示位置を返します。
     */
    const V2f& getPos() const noexcept
    {
        return mPos;
    }

    /*!
     *  @brief     表示位置を設定します。
     *  @param[in] pos 表示位置
     */
    void setPos(const V2f& pos) noexcept
    {
        mPos = pos;
    }

    /*!
     *  @brief  表示スケールを取得します。
     *  @return 現在の表示スケールを返します。
     */
    const V2f& getScale() const noexcept
    {
        return mScale;
    }

    /*!
     *  @brief     スケールを設定します。
     *  @param[in] scale スケール
     */
    void setScale(const V2f& scale) noexcept
    {
        mScale = scale;
    }

private:
    V2f mPos{.x = 0.f, .y = 0.f};   //! 表示位置
    V2f mScale{.x = 1.f, .y = 1.f}; //! 表示スケール
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------