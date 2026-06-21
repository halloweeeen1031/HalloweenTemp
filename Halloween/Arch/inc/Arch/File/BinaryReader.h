//------------------------------------------------------------------------------
/*! @file
 *  @brief      バイナリ読み込み
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Attribute.h"
#include "Core/Concept.h"
#include "Core/Macro.h"

// std
#include <filesystem>
#include <fstream>
#include <optional>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
class BinaryReader final
{
    HW_NOCOPYABLE(BinaryReader);
    HW_NOMOVABLE(BinaryReader);

public:
    /*!
     *  @brief     コンストラクタです。
     *  @param[in] file_path バイナリファイルのパス
     */
    explicit BinaryReader(const std::filesystem::path& file_path);

public:
    /*!
     *  @brief  バイナリファイルを開いているか取得します。
     *  @return 開いている場合は true 、それ以外の場合は false を返します。
     */
    HW_NODISCARD bool isOpen() const noexcept;

    /*!
     *  @brief  バイナリデータを指定の型として読み取ります。
     *  @tparam T トリビアルコピー可能な型
     *  @return 読み取りに成功した場合はその値、それ以外の場合は std::nullopt を返します。
     */
    template<TriviallyCopyable T>
    HW_NODISCARD std::optional<T> read();

private:
    /*!
     *  @brief ストリームが要求するバッファの要素型です。
     */
    using BufferChar = std::ifstream::char_type;

private:
    /*!
     *  @brief      バイナリを格納するバッファへキャストします。
     *  @param[out] ptr バッファとなるデータの先頭アドレス
     *  @return     バイナリデータを格納するバッファを返します。
     */
    template <TriviallyCopyable T>
    static BufferChar* toBuffer_(T* ptr) noexcept;

private:
    std::ifstream mFile; //! ファイルストリーム
};
//------------------------------------------------------------------------------
} // namespace halloween::system
#include "File/BinaryReader.hpp"