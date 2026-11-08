//------------------------------------------------------------------------------
//! @file
//! @brief     ラウンドロビン・スケジューリングで使用するジョブです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

#include "Halloween/Core/MacroDefine.h"

// std
#include <cstdint>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  @brief ラウンドロビン・スケジューリングで使用するジョブです。
 */
struct JobA final
{
public:
    /*!
     *  @brief ミリ秒です。
     */
    using Millisecond = std::uint64_t;

public:
    /*!
     *  @brief ジョブが完了したか取得します.
     * 
     *  @retval true  ジョブが完了しました。
     *  @retval false ジョブが実行中です。
     */
    ALGO_NODISCARD bool isCompleted() const noexcept
    {
        return (remain_time_ms <= 0);
    }

public:
    Millisecond remain_time_ms = 0;  //!< 残り実行時間 [ミリ秒]
};
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------