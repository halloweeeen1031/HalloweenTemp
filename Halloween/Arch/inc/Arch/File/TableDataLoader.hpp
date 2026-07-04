//------------------------------------------------------------------------------
/*! @file
 *  @brief      テーブルデータを読み取るクラス
 *  @author     Halloween
 *  @copyright  (C) Halloween
 *  @details    CSV エクスポーターによって出力されたバイナリデータを読み取ります。
 */
//------------------------------------------------------------------------------
#pragma once

// arch
#include "Core/Alias.h"
#include "File/BinaryReader.h"
#include "File/TableDataLoader.h"

// std
#include <tuple>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
template<TableData T>
std::vector<T> TableDataLoader::loadAll(const std::filesystem::path& file_path) const
{
    BinaryReader reader{file_path};
    if (!(reader.isOpen()))
    {
        // バイナリファイルが開けなかった
        return {};
    }

    const auto data_num = reader.read<s32>();
    if (!data_num || (*data_num) <= 0)
    {
        // テーブルデータが空
        return {};
    }

    const auto load_member_func = [&reader](auto& member) {

        // 読み込んだバイナリデータをメンバ変数に設定する
        using Member = std::remove_reference_t<decltype(member)>;
        if (const auto value = reader.read<Member>())
        {
            member = *value;
        }
    };

    std::vector<T> data_list{ToU64(*data_num)};
    for (auto& data : data_list)
    {
        Self::forEach_(data.members(), load_member_func);
    }

    return data_list;
}
//------------------------------------------------------------------------------
template<TableData T>
std::vector<T> TableDataLoader::loadAll() const
{
    return Self::loadAll<T>(T::cFilePath);
}
//------------------------------------------------------------------------------
template<typename Tuple, typename Func>
void TableDataLoader::forEach_(Tuple&& members, Func&& func)
{
    std::apply([&](auto&&... args) { (func(args), ...); }, members);
}
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------