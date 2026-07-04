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
#include "Core/Concept.h"

// std
#include <vector>
//------------------------------------------------------------------------------
namespace halloween::system {
//------------------------------------------------------------------------------
/*!
 *  @brief  テーブルデータ型であることを表すコンセプトです。
 *  @tparam T テーブルデータ型
 */
template<class T>
concept TableData = DefaultConstructible<T> && requires(T t)
{
    requires TupleLike<decltype(std::declval<T>().members())>;
};
//------------------------------------------------------------------------------
/*!
 *  @brief  テーブルデータを読み込むクラスです。
 */
class TableDataLoader final
{
    //! エイリアス
    using Self = TableDataLoader;

public:
    /*!
     *  @brief     全てのテーブルデータを読み込みます。
     *  @param[in] file_path テーブル (バイナリデータ) のパス
     *  @return    読み込んだテーブルデータのリストを返します。
     */
    template<TableData T>
    std::vector<T> loadAll(const std::filesystem::path& file_path) const;

    /*!
     *  @brief     全てのテーブルデータを読み込みます。
     *  @return    読み込んだテーブルデータのリストを返します。
     */
    template<TableData T>
    std::vector<T> loadAll() const;

private:
    /*!
     *  @brief     各メンバ変数に対する for each 処理です。
     *  @tparam    Tuple   タプル型
     *  @tparam    Func    関数型
     *  @param[in] members 各メンバ変数をまとめたタプル
     *  @param[in] func    各メンバ変数に対する処理
     */
    template<typename Tuple, typename Func>
    static void forEach_(Tuple&& members, Func&& func);
};
//------------------------------------------------------------------------------
} // namespace halloween::system
//------------------------------------------------------------------------------
#include "File/TableDataLoader.hpp"