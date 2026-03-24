//------------------------------------------------------------------------------
/*! @file
 *  @brief      アクターシステム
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
#include <list>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Actor;
//------------------------------------------------------------------------------
class ActorSystem final
{
    H_SINGLETON(ActorSystem);

public:
    /*!
     *  @brief  初期化処理です。
     *  @return 成功した場合は true を返します。
     */
    bool initialize();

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
     *  @brief     アクターを登録します。
     *  @param[in] p_actor 登録するアクター
     *  @param[in]         パスキー
     *  @return    登録に成功した場合は true を返します。
     */
    bool registerActor(Actor* p_actor, Passkey<Actor>) noexcept;

    /*!
     *  @brief     アクターを登録解除します。
     *  @param[in] p_actor 登録解除するアクター
     *  @param[in]         パスキー
     */
    void unregisterActor(Actor* p_actor, Passkey<Actor>) noexcept;

private:
    //! 登録可能なアクターの最大数
    static constexpr s32 cMaxActorNum = 256;

private:
    /*!
     *  @brief  アクターがいっぱいか取得します。
     *  @return 登録したアクターがいっぱいな場合は true を返します。
     */
    bool isActorFull_() const noexcept;

    /*!
     *  @brief     指定アクターを持っているか取得します。
     *  @param[in] p_actor チェックするアクター
     *  @return    アクターを持っている場合は true を返します。
     */
    bool hasActor_(const Actor* p_actor) const noexcept;

private:
    //! 登録したアクター
    std::list<Actor*> mpActors{};
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------