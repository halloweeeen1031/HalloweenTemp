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

    const auto load_var_func = [&reader](auto& var) {

        // 読み込んだバイナリデータをメンバ変数に設定する
        using ValueType = std::remove_reference_t<decltype(var)>;
        if (const auto value = reader.read<ValueType>())
        {
            var = *value;
        }
    };

    std::vector<T> data_list{ToU64(*data_num)};
    for (auto& data : data_list)
    {
        Self::forEach_(data.variables(), load_var_func);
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
void TableDataLoader::forEach_(Tuple&& vars, Func&& func)
{
    std::apply([&](auto&&... args) { (func(args), ...); }, vars);
}
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------