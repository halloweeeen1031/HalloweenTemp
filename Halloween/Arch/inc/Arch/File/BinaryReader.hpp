//------------------------------------------------------------------------------
/*! @file
 *  @brief      バイナリ読み込み
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "File/BinaryReader.h"
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template<TriviallyCopyable T>
HW_NODISCARD std::optional<T> BinaryReader::read()
{
    // データを読み取る
    if (T dst{}; mFile.read(BinaryReader::toBuffer_(&dst), sizeof(T)))
    {
        return dst;
    }

    // データの読み取りに失敗
    return std::nullopt;
}
//------------------------------------------------------------------------------
/*!*/
//------------------------------------------------------------------------------
template <TriviallyCopyable T>
static BinaryReader::BufferChar* BinaryReader::toBuffer_(T* ptr) noexcept
{
    return reinterpret_cast<BufferChar*>(ptr);
}
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------