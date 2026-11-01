//------------------------------------------------------------------------------
//! @file
//! @brief     RoundRobinScheduling のテストコードです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algo
#include "Halloween/Algorithm/Job.h"
#include "Halloween/Algorithm/RoundRobinScheduling.h"
//------------------------------------------------------------------------------
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace halloween::algorithm;
//------------------------------------------------------------------------------
namespace UnitTestAlgo {
//------------------------------------------------------------------------------
TEST_CLASS(RoundRobinSchedulingTest)
{
public:
    ///! 初期状態のテストです。
    TEST_METHOD(InitialState)
    {
        RoundRobinScheduling scheduler{};

        Assert::AreEqual(static_cast<Job::Millisecond>(0), scheduler.elapsedTime());

        // 初期状態（ジョブが空）で executeRound を呼び出した場合、即座に true が返ることを確認
        Assert::IsTrue(scheduler.executeRound(100));
    }

    //! ジョブの追加と最大容量制限のテストです。
    TEST_METHOD(AppendAndFull)
    {
        RoundRobinScheduling scheduler{};

        // クラス内の最大ジョブ数 (cMaxJobNum = 6) まで追加できることを確認
        for (std::size_t index = 0; index < RoundRobinScheduling::cMaxJobNum; ++index )
        {
            Job job{100};
            Assert::IsTrue(scheduler.append(job));
        }

        // 7個目の追加はバッファが満杯のため失敗（false を返却）するはず
        Job extra_job{100};
        Assert::IsFalse(scheduler.append(extra_job));
    }

    //! ラウンドロビン・スケジューリングの実行・クォンタム処理テストです。
    TEST_METHOD(ExecuteRoundRobin)
    {
        RoundRobinScheduling scheduler{};

        // 2つのジョブを追加
        // Job 1: 残り 150ms
        // Job 2: 残り 50ms
        Assert::IsTrue(scheduler.append(Job{150}));
        Assert::IsTrue(scheduler.append(Job{50}));

        // 1ラウンド目（クォンタム = 100ms）
        // - Job 1 は 100ms 実行され、残り 50ms で末尾に再エンキューされる
        // - Job 2 は 50ms で完了し、キューから削除される
        // 経過時間合計: 100 (Job 1) + 50 (Job 2) = 150ms
        bool all_completed = scheduler.executeRound(100);
        Assert::IsFalse(all_completed); // まだ Job 1 が残っているため false
        Assert::AreEqual(static_cast<Job::Millisecond>(150), scheduler.elapsedTime());

        // 2ラウンド目（クォンタム = 100ms）
        // - Job 1 の残りの 50ms が実行され、完了する
        // 経過時間合計: 150 + 50 = 200ms
        all_completed = scheduler.executeRound(100);
        Assert::IsTrue(all_completed); // すべてのジョブが完了したため true
        Assert::AreEqual(static_cast<Job::Millisecond>(200), scheduler.elapsedTime());
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgo
//------------------------------------------------------------------------------