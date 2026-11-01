//------------------------------------------------------------------------------
//! @file
//! @brief     ラウンドロビン・スケジューリングです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#pragma once

// algo
#include "Halloween/Algorithm/Job.h"
#include "Halloween/Container/FixedQueue.h"
#include "Halloween/Core/MacroDefine.h"

// std
#include <cstddef>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  @brief ラウンドロビン・スケジューリングです。
 */
class RoundRobinScheduling final
{
    ALGO_NOCOPYABLE(RoundRobinScheduling);
    ALGO_NOMOVABLE(RoundRobinScheduling);

public:
    /*!
     *  @brief 同時に実行可能なジョブ数です。
     */
    static constexpr std::size_t cMaxJobNum = 6;

public:
    /*!
     *  @brief コンストラクタです。
     */
    explicit RoundRobinScheduling() noexcept = default;

    /*!
     *  @brief デストラクタです。
     */
    ~RoundRobinScheduling() noexcept = default;

public:
    /*!
     *  @brief 経過時間を取得します。
     * 
     *  @return 追加したジョブの合計経過時間 [ミリ秒] を返します。
     */
    ALGO_NODISCARD Job::Millisecond elapsedTime() const noexcept;

public:
    /*!
     *  @brief ジョブを末尾に追加します。
     * 
     *  @param[in] job 追加するジョブです。
     * 
     *  @retval true  ジョブの追加に成功しました。
     *  @retval false ジョブの追加に失敗しました。
     */
    ALGO_NODISCARD bool append(const Job& job) noexcept;

    /*!
     *  @brief 各ジョブを 1 ラウンド実行します。
     * 
     *  @param[in] quantum クォンタム (CPU 時間の許容量) です。
     * 
     *  @retval true  ジョブが全て完了しました。
     *  @retval false 実行中のジョブがあります。
     */
    ALGO_NODISCARD bool executeRound(Job::Millisecond quantum = 100) noexcept;

private:
    /*!
     *  @brief ジョブのキューです。
     */
    using Jobs = container::FixedQueue<Job, cMaxJobNum>;

private:
    /*!
     *  @brief ジョブを 1 ラウンド実行します。
     *
     *  @param[out] p_job   実行するジョブです。
     *  @param[in]  quantum クォンタム (CPU 時間の許容量) です。
     */
    void  execute_(Job* p_job, Job::Millisecond quantum) noexcept;

private:
    Jobs mJobs{}; //!< 実行中のジョブです。

    Job::Millisecond mElapsedTime = 0; //!< 経過時間 [ミリ秒]
};
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------