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
#include "SDLFramework/Config.h"
#include "SDLFramework/TimeSystem.h"
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class TimeSystem::Impl final
{
public:
    /*!
     *  @brief  今の時間を取得します。
     *  @return 今の時間 [ns] を返します。
     */
    static u64 GetNowTimeNs();

public:
    /*!
     *  @brief     遅延時間を指定して待ちます。
     *  @param[in] delay_time_ns 遅延時間 [ns]
     */
    static void DelayNs(u64 delay_time_ns);
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------