//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL タイムシステム
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/TimeSystem.h"

// framework
#include "SDLFramework/DebugMacroDefine.h"

// sdl
#include "SDL3/SDL_timer.h"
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
    mLastTimeNs = getNowTimeNs_();

    return true;
}
//------------------------------------------------------------------------------
void TimeSystem::finalize()
{
}
//------------------------------------------------------------------------------
void TimeSystem::update()
{
    waitUntilNextFrame_();

    const u64 current_frame_start_time_ns = getNowTimeNs_(); // 待機後の現在のフレーム開始時間
    {
        const u64 diff_time_ns = current_frame_start_time_ns - mLastTimeNs;
        mDeltaTime = ToF32(diff_time_ns) / cSecToNs;
    }
    mLastTimeNs = current_frame_start_time_ns;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
u64 TimeSystem::getNowTimeNs_() const
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_GetTicksNS
    const u64 now_time_ns = SDL_GetTicksNS();
    return now_time_ns;
}
//------------------------------------------------------------------------------
u64 TimeSystem::getNextFrameStartTimeNs_() const noexcept
{
    const u64 start_time_ns = mLastTimeNs + cBaseFrameTimeNs;
    return start_time_ns;
}
//------------------------------------------------------------------------------
u64 TimeSystem::calcDelayTimeNsUntilNextFrame_(u64 now_time_ns) const noexcept
{
    if ( const u64 start_time_ns = getNextFrameStartTimeNs_();
        now_time_ns < start_time_ns )
    {
        const u64 delay_time_ns = start_time_ns - now_time_ns;
        return delay_time_ns;
    }

    // 一定時間経過しているため、待機しない
    return 0;
}
//------------------------------------------------------------------------------
void TimeSystem::waitUntilNextFrame_()
{
    if ( const u64 now_time_ns   = getNowTimeNs_(),
                   delay_time_ns = calcDelayTimeNsUntilNextFrame_(now_time_ns);
         delay_time_ns > 0 )
    {
        FW_LOG_DEBUG("Wait {} ns until next frame...", delay_time_ns);

        // NOTE() https://wiki.libsdl.org/SDL3/SDL_DelayNS
        SDL_DelayNS(delay_time_ns);
    }
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------