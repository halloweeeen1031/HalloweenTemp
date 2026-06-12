//------------------------------------------------------------------------------
/*! @file
 *  @brief      シーンクラスのインターフェース
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Alias.h"
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class IScene
{
public:
    /*!
     *  @brief デストラクタです。
     */
    virtual ~IScene() noexcept = default;

public:
    /*!
     *  @brief 初期化処理です。
     */
    virtual void initialize() = 0;

    /*!
     *  @brief     更新処理です。
     *  @param[in] delta_time デルタタイム
     */
    virtual void update(f32 delta_time) = 0;

    /*!
     *  @brief 終了処理です。
     */
    virtual void finalize() = 0;

public:
    /*!
     *  @brief シーンが実行中か取得します。
     *  @return シーンが実行中の場合は true、それ以外の場合は false を返します。
     */
    virtual bool isRunning() const noexcept = 0;
};
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------