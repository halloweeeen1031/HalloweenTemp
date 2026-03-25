//------------------------------------------------------------------------------
/*! @file
 *  @brief      ステートのインターフェース
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Actor;
//------------------------------------------------------------------------------
class IState
{
public:
    /*!
     *  @brief デストラクタです。
     */
    virtual ~IState() noexcept = default;

public:
    /*!
     *  @brief ステートの入場処理です。
     */
    virtual void enter() = 0;

    /*!
     *  @brief      ステートの更新処理です。
     *  @param[out] p_actor    ステート持つアクター
     *  @param[in]  delta_time デルタタイム
     *  @return     次のステートを返します。
     */
    virtual u64 update(Actor* p_actor, f32 delta_time) = 0;

    /*!
     *  @brief ステートの退場処理です。
     */
    virtual void exit() = 0;

protected:
    /*!
     *  @brief コンストラクタです。
     */
    IState() = default;
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------