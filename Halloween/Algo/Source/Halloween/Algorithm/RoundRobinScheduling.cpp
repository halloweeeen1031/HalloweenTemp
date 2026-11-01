//------------------------------------------------------------------------------
//! @file
//! @brief     ラウンドロビン・スケジューリングです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "Halloween/Algorithm/RoundRobinScheduling.h"

// std
#include <algorithm>
#include <limits>
//------------------------------------------------------------------------------
namespace halloween::algorithm {
//------------------------------------------------------------------------------
/*!
 *  ゲッター群
 */
//------------------------------------------------------------------------------
Job::Millisecond RoundRobinScheduling::elapsedTime() const noexcept
{
    return mElapsedTime;
}
//------------------------------------------------------------------------------
/*!
 *  ジョブ操作関数群
 */
//------------------------------------------------------------------------------
bool RoundRobinScheduling::append(const Job& job) noexcept
{
    if (mJobs.isFull())
    {
        // これ以上、ジョブが実行できないため
        return false;
    }

    mJobs.enqueue(job);

    return true;
}
//------------------------------------------------------------------------------
bool RoundRobinScheduling::executeRound(const Job::Millisecond quantum) noexcept
{
    if (quantum <= 0)
    {
        // 実行しているジョブがあるかで判定
        return mJobs.isEmpty();
    }

    const Jobs::SizeType job_cnt = mJobs.size();
    for (Jobs::SizeType index = 0; index < job_cnt; ++index)
    {
        auto* p_job = mJobs.front();
        if (!p_job)
        {
            // 実行するジョブがない
            break;
        }

        // 実行するジョブを取り出す
        Job job = *p_job;
        mJobs.dequeue();

        execute_(&job, quantum);
        if (job.isCompleted())
        {
            continue;
        }

        // 完了していないジョブは中断扱いに
        mJobs.enqueue(job);
    }

    return mJobs.isEmpty();
}
//------------------------------------------------------------------------------
/*!
 *  ジョブ操作関数群
 */
//------------------------------------------------------------------------------
void RoundRobinScheduling::execute_(Job* p_job, Job::Millisecond quantum) noexcept
{
    if (!p_job)
    {
        // 実行するジョブがない
        return;
    }

    using Limits = std::numeric_limits<Job::Millisecond>;

    // ジョブの実行時間を計算
    const auto execution_time = std::min(p_job->remain_time_ms, quantum);

    // 経過時間を更新
    p_job->remain_time_ms -= execution_time;
    mElapsedTime          += std::min(execution_time, Limits::max() - mElapsedTime);
}
//------------------------------------------------------------------------------
} // namespace halloween::algorithm
//------------------------------------------------------------------------------