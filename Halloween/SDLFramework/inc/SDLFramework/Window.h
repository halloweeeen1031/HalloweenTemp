//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL ウインドウ
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// framework
#include "SDLFramework/Alias.h"
#include "SDLFramework/Handle.h"

// std
#include <memory>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
class Window final
{
public:
    /*!
     *  @brief  コンストラクタです。
     */
    Window();

    /*!
     *  @brief  デストラクタです。
     */
    ~Window();

public:
    /*!
     *  @brief  ウインドウのハンドルを取得します。
     *  @return ハンドルを返します。
     */
    Handle getHandle() const noexcept;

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
    //! ウインドウクラスの実体
    class Impl;

private:
    std::unique_ptr<Impl> mpImpl; //! ウインドウ
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------