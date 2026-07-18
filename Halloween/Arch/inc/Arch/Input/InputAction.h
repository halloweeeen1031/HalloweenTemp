//------------------------------------------------------------------------------
/*! @file
 *  @brief      入力アクション
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Alias.h"
#include "Core/Attribute.h"

// std
#include <array>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class InputAction final
{
    //! エイリアス
    using Self = InputAction;

public:
    /*!
     *  @brief  キーが押されたか取得します。
     *  @return 入力が開始された場合は true 、それ以外の場合は false を返します。
     */
    HW_NODISCARD bool isPressed() const noexcept
    {
        return mState == EState::Pressed;
    }

    /*!
     *  @brief  キーが長押しされているか取得します。
     *  @return 入力が継続している場合は true 、それ以外の場合は false を返します。
     */
    HW_NODISCARD bool isHold() const noexcept
    {
        return mState == EState::Hold;
    }

    /*!
     *  @brief  キーが離されたか取得します。
     *  @return 入力を終了した場合は true 、それ以外の場合は false を返します。
     */
    HW_NODISCARD bool isReleased() const noexcept
    {
        return mState == EState::Released;
    }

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

private:
    /*!
     *  @brief 入力のステートです。
     */
    enum class EState : u8
    {
        None,     //! 入力なし
        Pressed,  //! 入力開始
        Hold,     //! 入力中
        Released, //! 入力終了

        Count //! ステート数
    };

private:
    /*!
     *  @brief ステート更新の関数型です。
     */
    using StateUpdateFunc = EState(Self::*)(bool) const noexcept;

    /*!
     *  @brief ステート更新の関数テーブル型です。
     */
    using StateUpdateFuncTable = std::array<StateUpdateFunc, ToSizeT(EState::Count)>;

private:
    /*!
     *  @brief     入力がない場合の更新処理です。
     *  @param[in] is_pressed 入力が開始されたか
     *  @return    更新後のステートを返します。
     */
    EState updateInNone_(bool is_pressed) const noexcept;

    /*!
     *  @brief     入力を開始した場合の更新処理です。
     *  @param[in] is_pressed 入力が開始されたか
     *  @return    更新後のステートを返します。
     */
    EState updateInPressed_(bool is_pressed) const noexcept;
    
    /*!
     *  @brief     入力中の場合の更新処理です。
     *  @param[in] is_pressed 入力が開始されたか
     *  @return    更新後のステートを返します。
     */
    EState updateInHold_(bool is_pressed) const noexcept;

    /*!
     *  @brief     入力が終了した場合の更新処理です。
     *  @param[in] is_pressed 入力が開始されたか
     *  @return    更新後のステートを返します。
     */
    EState updateInReleased_(bool is_pressed) const noexcept;

private:
    /*!
     *  @brief ステートの更新回数をインクリメントします。
     */
    void incrementUpdateCount_() noexcept;

    /*!
     *  @brief     ステートを変更します。
     *  @param[in] state 変更するステート
     */
    void changeState_(EState state) noexcept;

private:
    //! ステート更新の関数テーブル
    static constexpr StateUpdateFuncTable cStateUpdateFuncTable =
    {
        &Self::updateInNone_,
        &Self::updateInPressed_,
        &Self::updateInHold_,
        &Self::updateInReleased_
    };

private:
    EState mState       = EState::None;  //! 現在の入力ステート
    u32    mUpdateCount = 0;             //! ステートの更新回数
};
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------