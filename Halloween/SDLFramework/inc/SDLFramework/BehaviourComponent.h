//------------------------------------------------------------------------------
/*! @file
 *  @brief      ビヘイビアコンポーネント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"
#include "SDLFramework/IComponent.h"

// std
#include <functional>
#include <unordered_map>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class BehaviourComponent final : public IComponent
{
    //! エイリアス
    using Super = IComponent;
    using Self  = BehaviourComponent;

public:
    /*!
     *  @brief ステート ID です。
     */
    using StateId = u64;

public:
    /*!
     *  @brief      コンストラクタです。
     *  @param[out] p_actor コンポーネントを持つアクター
     */
    explicit BehaviourComponent(Actor* p_actor);

    /*!
     *  @brief デストラクタです。
     */
    virtual ~BehaviourComponent() noexcept;

public:
    /*!
     *  @brief 更新処理です。
     */
    virtual void update() override final;

public:
    /*!
     *  @brief  ステート ID を取得します。
     *  @return 現在のステート ID を返します。
     */
    StateId getStateId() const noexcept
    {
        return mStateId;
    }

public:
    /*!
     *  @brief     ステートの更新関数をバインドします。
     *  @tparam T  クラス型
     *  @param[in] state_id ステート ID
     *  @param[in] p_self   バインドする処理を持つインスタンス
     *  @param[in] func     メンバ関数ポインタ
     */
    template<class T>
    void bindUpdateFunc(StateId state_id, T* p_self, StateId(T::* func)(Actor*, f32));

    /*!
     *  @brief     ステートの更新関数をバインドします。
     *  @param[in] state_id ステート ID
     *  @param[in] func     関数ポインタ
     */
    void bindUpdateFunc(StateId state_id, StateId(* func)(Actor*, f32));

private:
    /*!
     *  @brief ステートの更新関数の型です。
     */
    using StateUpdateFunc = std::function<StateId(Actor*, f32)>;

    /*!
     *  @brief ステートの更新関数テーブルの型です。
     */
    using StateUpdateFuncTable = std::unordered_map<StateId, StateUpdateFunc>;

private:
    Actor* mpActor = nullptr; //! アクター

    StateUpdateFuncTable mStateUpdateFuncTable; //! ステートの更新関数テーブル
    StateId              mStateId = 0;          //! 現在のステート
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#include "SDLFramework/BehaviourComponent.hpp"
//------------------------------------------------------------------------------