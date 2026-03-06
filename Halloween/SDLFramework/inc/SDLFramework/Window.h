//------------------------------------------------------------------------------
/*! @file
 *  @brief      SDL フレームワーク
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// std
#include <cstdint>
//------------------------------------------------------------------------------
namespace halloween {
//------------------------------------------------------------------------------
//! 
using s32 = std::int32_t;
//! ハンドル
using Handle = void*;
//------------------------------------------------------------------------------
//! ウインドウ
class Window final
{
public:
    /*!
     *  @brief  コンストラクタです。
     */
    Window() = default;

    /*!
     *  @brief  デストラクタです。
     */
    ~Window() = default;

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
     *  @brief  ウインドウの破棄します。
     */
    void destroy();

private:
    Handle mHandle = nullptr; //! ウインドウハンドル
};
//------------------------------------------------------------------------------
}  //  namespace halloween
//------------------------------------------------------------------------------