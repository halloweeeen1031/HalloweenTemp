//------------------------------------------------------------------------------
/*! @file
 *  @brief      デバッグロガー
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once
#include "SDLFramework/DebugLogger.h"

// std
#include <string>
#include <utility>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
#if _DEBUG
//------------------------------------------------------------------------------
template<typename... Args>
void DebugLogger::LogError(std::format_string<Args...> fmt, Args&&... args)
{
    const std::string msg = std::format(fmt, std::forward<Args>(args)...);
    LogError(msg);
}
//------------------------------------------------------------------------------
template<typename... Args>
void DebugLogger::LogWarning(std::format_string<Args...> fmt, Args&&... args)
{
    const std::string msg = std::format(fmt, std::forward<Args>(args)...);
    LogWarning(msg);
}
//------------------------------------------------------------------------------
template<typename... Args>
void DebugLogger::LogDebug(std::format_string<Args...> fmt, Args&&... args)
{
    const std::string msg = std::format(fmt, std::forward<Args>(args)...);
    LogDebug(msg);
}
//------------------------------------------------------------------------------
#endif // _DEBUG
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
