//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL ウインドウ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "SDLFramework/Window.h"

// framework
#include "SDLFramework/DebugMacroDefine.h"

// sdl3
#include <SDL3/SDL_video.h>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
/*!
 *  宣言
 */
//------------------------------------------------------------------------------
class Window::Impl final
{
public:
    /*!
     *  @brief  コンストラクタです。
     */
    Impl() = default;

    /*!
     *  @brief  デストラクタです。
     */
    ~Impl()
    {
        destroy();
    }

public:
    /*!
     *  @brief  ウインドウが有効か取得します。
     *  @return 有効な場合は true を返します。
     */
    bool isValid() const noexcept
    {
        const bool is_valid = mpWindow;
        return is_valid;
    }

    /*!
     *  @brief  ハンドルを取得します。
     *  @return ハンドルを返します。
     */
    Handle getHandle() const noexcept
    {
        return mpWindow;
    }

public:
    /*!
     *  @brief     ウインドウの作成します。
     *  @param[in] width  ウインドウの横幅
     *  @param[in] height ウインドウの縦幅
     *  @return    成功した場合は true を返し、それ以外は false を返します。
     */
    bool create(s32 width, s32 height);

    /*!
     *  @brief  ウインドウを破棄します。
     */
    void destroy();

private:
    SDL_Window* mpWindow = nullptr; //! ウインドウ
};
//------------------------------------------------------------------------------
/*!
 *  ウインドウの実体クラス
 */
//------------------------------------------------------------------------------
bool Window::Impl::create(s32 width, s32 height)
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_CreateWindow
    mpWindow = SDL_CreateWindow("SDL Framework", width, height, SDL_WINDOW_OPENGL);

    // NOTE() https://wiki.libsdl.org/SDL3/SDL_GetError
    FW_LOG_ERROR_UNLESS(mpWindow, "Could not create window. [{}]", SDL_GetError());

    return isValid();
}
//------------------------------------------------------------------------------
void Window::Impl::destroy()
{
    // NOTE() https://wiki.libsdl.org/SDL3/SDL_DestroyWindow
    SDL_DestroyWindow(mpWindow);

    mpWindow = nullptr;
}
//------------------------------------------------------------------------------
/*!
 *  ウインドウ
 */
//------------------------------------------------------------------------------
Window::Window()
    : mpImpl(std::make_unique<Impl>())
{
}
//------------------------------------------------------------------------------
Window::~Window()
{
}
//------------------------------------------------------------------------------
Handle Window::getHandle() const noexcept
{
    return mpImpl->getHandle();
}
//------------------------------------------------------------------------------
bool Window::create(s32 width, s32 height)
{
    if ( mpImpl->isValid() )
    {
        FW_LOG_WARNING("Window has already been created.");
        return true;
    }

    return mpImpl->create(width, height);
}
//------------------------------------------------------------------------------
void Window::destroy()
{
    if ( !(mpImpl->isValid()) )
    {
        FW_LOG_WARNING("Window has not been created.");
        return;
    }

    mpImpl->destroy();
}
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------