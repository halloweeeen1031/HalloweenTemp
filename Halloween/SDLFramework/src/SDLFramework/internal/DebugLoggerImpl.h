//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL デバッグロガー
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Config.h"
#include "SDLFramework/DebugLogger.h"
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class DebugLogger::Impl final
{
public:
    /*!
     *  @brief     エラーログを出力します。
     *  @param[in] msg 出力するメッセージ
     */
    static void LogError(const std::string& msg);

    /*!
     *  @brief     ワーニングログを出力します。
     *  @param[in] msg 出力するメッセージ
     */
    static void LogWarning(const std::string& msg);

    /*!
     *  @brief     デバッグログを出力します。
     *  @param[in] msg 出力するメッセージ
     */
    static void LogDebug(const std::string& msg);
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------