//------------------------------------------------------------------------------
/*! @file
 *  @brief      デバッグロガー
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/DebugLogger.h"

// sdl3
#include <SDL3/SDL_log.h>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
#if _DEBUG
//------------------------------------------------------------------------------
void DebugLogger::LogError(const std::string& msg)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_LogError
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s\n", msg.c_str());
}
//------------------------------------------------------------------------------
void DebugLogger::LogWarning(const std::string& msg)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_LogWarn
    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "%s\n", msg.c_str());
}
//------------------------------------------------------------------------------
void DebugLogger::LogDebug(const std::string& msg)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_LogDebug
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "%s\n", msg.c_str());
}
//------------------------------------------------------------------------------
#endif // _DEBUG
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------
