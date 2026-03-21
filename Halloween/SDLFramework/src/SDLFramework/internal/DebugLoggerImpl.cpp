//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL デバッグロガー
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "DebugLoggerImpl.h"

// framework
#include "SDLFramework/DebugLogger.h"

// sdl3
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL
//------------------------------------------------------------------------------
#include <SDL3/SDL_log.h>
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL
//------------------------------------------------------------------------------
#if FW_FEATURE_SDL & _DEBUG
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
void DebugLogger::Impl::LogError(const std::string& msg)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_LogError
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s\n", msg.c_str());
}
//------------------------------------------------------------------------------
void DebugLogger::Impl::LogWarning(const std::string& msg)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_LogWarn
    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s\n", msg.c_str());
}
//------------------------------------------------------------------------------
void DebugLogger::Impl::LogDebug(const std::string& msg)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_LogDebug
    SDL_Log("%s\n", msg.c_str());
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
#endif  //  FW_FEATURE_SDL  & _DEBUG
//------------------------------------------------------------------------------