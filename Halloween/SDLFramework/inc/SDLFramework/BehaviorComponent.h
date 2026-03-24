//------------------------------------------------------------------------------
/*! @file
 *  @brief      ビヘイビアコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/IComponent.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class BehaviorComponent final : public IComponent
{
    //! エイリアス
    using Super = IComponent;
    using Self  = BehaviorComponent;

public:
    /*!
     *  @brief      コンストラクタです。
     *  @param[out] p_actor コンポーネントを持つアクター
     */
    BehaviorComponent(Actor* p_actor);

    /*!
     *  @brief デストラクタです。
     */
    virtual ~BehaviorComponent() noexcept;

public:
    /*!
     *  @brief 更新処理です。
     */
    virtual void update() override final;

private:
    Actor* mpActor = nullptr; //! アクター
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------