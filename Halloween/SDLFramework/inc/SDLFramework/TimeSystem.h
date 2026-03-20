//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL タイムシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"
#include "SDLFramework/Singleton.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class TimeSystem final
{
    H_SINGLETON(TimeSystem);

public:
    /*!
     *  @brief  初期化処理です。
     *  @return 成功した場合は true を返します。
     */
    bool initialize();

    /*!
     *  @brief  終了処理です。
     */
    void finalize();

    /*!
     *  @brief  更新処理です。
     */
    void update();

public:
    /*!
     *  @brief  デルタタイムを取得します。
     *  @return デルタタイムを返します。
     */
    f32 getDeltaTime() const noexcept
    {
        return mDeltaTime;
    }

private:
    static constexpr u64 cSecToNs         = 1'000'000'000;       //! 秒をナノ秒に変換するための係数
    static constexpr u64 cBaseFPS         = 60;                  //! ベースの FPS
    static constexpr u64 cBaseFrameTimeNs = cSecToNs / cBaseFPS; //! 1 フレームの時間 [ns]

private:
    /*!
     *  @brief  今の時間を取得します。
     *  @return この処理を呼び出した瞬間の時間 [ns] を返します。
     */
    u64 getNowTimeNs_() const;

    /*!
     *  @brief  次のフレーム開始時間を取得します。
     *  @return 開始時間 [ns] を返します。
     */
    u64 getNextFrameStartTimeNs_() const noexcept;

    /*!
     *  @brief     次のフレーム開始までの遅延時間を計算します。
     *  @param[in] now_time_ns 今の時間 [ns]
     *  @return    遅延時間 [ns] を返します。
     */
    u64 calcDelayTimeNsUntilNextFrame_(u64 now_time_ns) const noexcept;

    /*!
     *  @brief 次のフレーム開始まで待ちます。
     */
    void waitUntilNextFrame_();

private:
    u64 mLastTimeNs = 0;   //! システムの初期化から経過した時間 [ns]
    f32 mDeltaTime  = 0.f; //! 前フレームとの時間差 [sec]
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------