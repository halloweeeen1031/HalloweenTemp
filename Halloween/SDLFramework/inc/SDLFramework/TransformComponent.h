//------------------------------------------------------------------------------
/*! @file
 *  @brief      位置とスケールの制御コンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Vector2.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class TransformComponent final
{
    //! エイリアス
    using Self = TransformComponent;

public:
    /*!
     *  @brief  コンストラクタです。
     */
    TransformComponent();

    /*!
     *  @brief  デストラクタです。
     */
    ~TransformComponent() noexcept;

public:
    /*!
     *  @brief  表示位置を取得します。
     *  @return 表示位置を返します。
     */
    const V2f& getPos() const noexcept
    {
        return mPos;
    }

    /*!
     *  @brief     表示位置を設定します。
     *  @param[in] 表示位置
     */
    void setPos(const V2f& pos) noexcept
    {
        mPos = pos;
    }

public:
    /*!
     *  @brief  スケールを取得します。
     *  @return スケールを返します。
     */
    const V2f& getScale() const noexcept
    {
        return mScale;
    }

    /*!
     *  @brief     スケールを設定します。
     *  @param[in] スケール
     */
    void setScale(const V2f& scale) noexcept
    {
        mScale = scale;
    }

private:
    V2f mPos{.x = 0.f, .y = 0.f};   //! 表示位置
    V2f mScale{.x = 1.f, .y = 1.f}; //! スケール
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------