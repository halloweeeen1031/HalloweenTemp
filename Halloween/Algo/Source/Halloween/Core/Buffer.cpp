//------------------------------------------------------------------------------
//! @file
//! @brief     コンテナ共通で使用するバッファです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------

// algo
#include "Halloween/Core/Buffer.h"

// std
#include <cassert>
#include <cstddef>
#include <new>
#include <utility>
//------------------------------------------------------------------------------
namespace halloween::container {
//------------------------------------------------------------------------------
/*!
 *  コンストラクタ / デストラクタ
 */
//------------------------------------------------------------------------------
Buffer::Buffer(const SizeType buffer_size) noexcept
{
    allocate(buffer_size, ALGO_DEFAULT_NEW_ALIGNMENT);
}
//------------------------------------------------------------------------------
Buffer::Buffer(const SizeType buffer_size, const SizeType alignment) noexcept
{
    allocate(buffer_size, alignment);
}
//------------------------------------------------------------------------------
Buffer::~Buffer() noexcept
{
    free();
}
//------------------------------------------------------------------------------
/*!
 *  要素アクセス
 */
 //------------------------------------------------------------------------------
std::byte* Buffer::get(const SizeType index) noexcept
{
    // std::as_const - cpprefjp C++日本語リファレンス
    // https://cpprefjp.github.io/reference/utility/as_const.html

    // NOTE() const 版の実装と同じため
    return const_cast<std::byte*>(std::as_const(*this).get(index));
}
//------------------------------------------------------------------------------
const std::byte* Buffer::get(const SizeType index) const noexcept
{
    if ( !isAllocated() )
    {
        return nullptr;
    }

    if ( index >= mSize )
    {
        assert(false && "確保しているバッファの範囲外です。");
        return nullptr;
    }

    const auto* data = &(mBuffer[index]);
    return data;
}
//------------------------------------------------------------------------------
/*!
 *  バッファ確保 / 解放
 */
//------------------------------------------------------------------------------
void Buffer::allocate(const SizeType buffer_size, const SizeType alignment) noexcept
{
    if( !isAllocatable_(buffer_size, alignment) )
    {
        return;
    }

    // 生メモリを確保
    auto* buffer = ::operator new[](buffer_size, std::align_val_t(alignment), std::nothrow);
    if ( !buffer )
    {
        assert(false && "バッファの確保に失敗しました。");
        return;
    }

    // 確保したバッファを設定
    mBuffer    = static_cast<std::byte*>(buffer);
    mSize      = buffer_size;
    mAlignment = alignment;
}
//------------------------------------------------------------------------------
void Buffer::free() noexcept
{
    if ( !isAllocated() )
    {
        return;
    }

    // 生メモリを解放
    ::operator delete[](mBuffer, mSize, std::align_val_t(mAlignment));

    mBuffer    = nullptr;
    mSize      = 0;
    mAlignment = 0;
}
//------------------------------------------------------------------------------
/*!
 *  確保するバッファの条件チェック
 */
//------------------------------------------------------------------------------
bool Buffer::isSizeValid_(const SizeType size) const noexcept
{
    const bool is_valid = (size > 0);
    assert(is_valid && "バッファサイズは 0 より大きい値を指定してください。");

    return is_valid;
}
//------------------------------------------------------------------------------
bool Buffer::isAlignmentValid_(const SizeType alignment) const noexcept
{
    const bool is_valid = std::has_single_bit(alignment);
    assert(is_valid && "アライメントは 2 のべき乗である必要があります。");

    return is_valid;
}
//------------------------------------------------------------------------------
bool Buffer::isAllocatable_(const SizeType buffer_size, const SizeType alignment) const noexcept
{
    if ( isAllocated() )
    {
        assert(false && "既にバッファが確保されています。");
        return false;
    }
    if ( !isSizeValid_(buffer_size) )
    {
        return false;
    }
    if ( !isAlignmentValid_(alignment) )
    {
        return false;
    }

    return true;
}
//------------------------------------------------------------------------------
} // namespace halloween::container
//------------------------------------------------------------------------------