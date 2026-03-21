//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL タイムシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/TimeSystem.h"

// framework
#include "internal/TimeSystemImpl.h"
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
TimeSystem::TimeSystem()
{
}
//------------------------------------------------------------------------------
TimeSystem::~TimeSystem()
{
}
//------------------------------------------------------------------------------
/*!
 *  初期化 / 終了
 */
//------------------------------------------------------------------------------
bool TimeSystem::initialize()
{
    mLastTimeNs = Impl::getNowTimeNs();

    return true;
}
//------------------------------------------------------------------------------
void TimeSystem::finalize()
{
    // NOTE() 現状は処理がない
}
//------------------------------------------------------------------------------
/*!
 *  更新処理
 */
//------------------------------------------------------------------------------
void TimeSystem::update()
{
    waitUntilNextFrame_();

    const u64 start_time_ns = Impl::getNowTimeNs(); // 待機後の現在のフレーム開始時間
    {
        const u64 diff_time_ns = start_time_ns - mLastTimeNs;
        mDeltaTime = ToF32(diff_time_ns) * cNsToSec;
    }
    mLastTimeNs = start_time_ns;
}
//------------------------------------------------------------------------------
/*!
 *  ゲッター
 */
//------------------------------------------------------------------------------
u64 TimeSystem::getNextFrameStartTimeNs_() const noexcept
{
    const u64 start_time_ns = mLastTimeNs + cBaseFrameTimeNs;
    return start_time_ns;
}
//------------------------------------------------------------------------------
u64 TimeSystem::calcWaitTimeNs_(u64 now_time_ns, u64 next_time_ns) const noexcept
{
    if ( now_time_ns >= next_time_ns )
    {
        // 時間を過ぎているため待機しない
        return 0;
    }

    const u64 wait_time_ns = next_time_ns - now_time_ns;
    return wait_time_ns;
}
//------------------------------------------------------------------------------
/*!
 *  遅延
 */
//------------------------------------------------------------------------------
void TimeSystem::waitUntilNextFrame_()
{
    const u64 now_time_ns  = Impl::getNowTimeNs();       // 現在の時間
    const u64 next_time_ns = getNextFrameStartTimeNs_(); // 次のフレーム開始時間

    if ( const u64 wait_time_ns = calcWaitTimeNs_(now_time_ns, next_time_ns);
         wait_time_ns > 0 )
    {
        FW_LOG_DEBUG("Wait {} ns until next frame...", wait_time_ns);

        Impl::DelayNs(wait_time_ns);
    }
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------