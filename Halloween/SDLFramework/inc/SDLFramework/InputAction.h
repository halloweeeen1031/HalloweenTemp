//------------------------------------------------------------------------------
/*! @file
 *  @brief      入力アクション
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"

// std
#include <functional>
#include <unordered_map>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class InputAction final
{
public:
    /*!
     *  @brief コンストラクタです。
     */
    InputAction();

    /*!
     *  @brief デストラクタです。
     */
    ~InputAction() noexcept = default;

public:
    /*!
     *  @brief 入力ステートをリセットします。
     */
    void reset() noexcept;

    /*!
     *  @brief     入力ステートを更新します。
     *  @param[in] is_pressed 入力が開始されたか
     */
    void update(bool is_pressed) noexcept;

public:
    /*!
     *  @brief  キーが押されたか取得します。
     *  @return 入力が開始された場合は true を返します。
     */
    bool isPressed() const noexcept
    {
        const bool is_pressed = (mState == EState::Pressed);
        return is_pressed;
    }
    
    /*!
     *  @brief  キーが長押しされているか取得します。
     *  @return 入力が継続している場合は true を返します。
     */
    bool isHold() const noexcept
    {
        const bool is_hold = (mState == EState::Hold);
        return is_hold;
    }

    /*!
     *  @brief  キーが離されたか取得します。
     *  @return 入力を終了した場合は true を返します。
     */
    bool isReleased() const noexcept
    {
        const bool is_released = (mState == EState::Released);
        return is_released;
    }

private:
    /*!
     *  @brief 入力のステートです。
     */
    enum class EState : u8
    {
        None,    //! 入力なし
        Pressed, //! 入力開始
        Hold,    //! 入力中
        Released //! 入力終了
    };

private:
    /*!
     *  @brief ステートの更新関数の型です。
     */
    using StateUpdateFunc = std::function<EState(bool)>;

    /*!
     *  @brief ステートの更新関数テーブルの型です。
     */
    using StateUpdateFuncTable = std::unordered_map<EState, StateUpdateFunc>;

private:
    /*!
     *  @brief     ステートの更新関数をバインドします。
     *  @tparam T  クラス型
     *  @param[in] p_self バインドする処理を持つインスタンス
     *  @param[in] func   メンバ関数ポインタ
     *  @return    バインドされた関数オブジェクトを返します。
     */
    template<class T>
    StateUpdateFunc bindUpdateFunc_(T* p_self, EState(T::* func)(bool) noexcept) const noexcept;

private:
    /*!
     *  @brief     EState::None の更新処理です。
     *  @param[in] is_pressed 入力が開始されたか
     *  @return    更新後のステートを返します。
     */
    EState stateNoneUpdate_(bool is_pressed) noexcept;

    /*!
     *  @brief     EState::Pressed の更新処理です。
     *  @param[in] is_pressed 入力が開始されたか
     *  @return    更新後のステートを返します。
     */
    EState statePressedUpdate_(bool is_pressed) noexcept;
    
    /*!
     *  @brief     EState::Hold の更新処理です。
     *  @param[in] is_pressed 入力が開始されたか
     *  @return    更新後のステートを返します。
     */
    EState stateHoldUpdate_(bool is_pressed) noexcept;

    /*!
     *  @brief     EState::Released の更新処理です。
     *  @param[in] is_pressed 入力が開始されたか
     *  @return    更新後のステートを返します。
     */
    EState stateReleasedUpdate_(bool is_pressed) noexcept;

private:
    //! ステートの更新関数テーブル
    const StateUpdateFuncTable mStateUpdateFuncTable;

    EState mState            = EState::None; //! 入力ステート
    u64    mStateUpdateCount = 0;            //! ステートの更新回数
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#include "SDLFramework/InputAction.hpp"
//------------------------------------------------------------------------------