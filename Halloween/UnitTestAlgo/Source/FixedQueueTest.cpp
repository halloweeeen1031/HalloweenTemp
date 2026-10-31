//------------------------------------------------------------------------------
//! @file
//! @brief     Queue のテストコードです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algo
#include "Halloween/Container/FixedQueue.h"
//------------------------------------------------------------------------------
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace halloween::container;
//------------------------------------------------------------------------------
namespace UnitTestAlgo {
//------------------------------------------------------------------------------
struct TestObject
{
public:
    TestObject(std::int32_t v) noexcept
        : value{v}
    {
        ++sInstanceCount;
    }

    ~TestObject() noexcept
    {
        --sInstanceCount;
    }

    // コピー / ムーブ構築の挙動追跡（必要に応じて）
    TestObject(const TestObject& other) noexcept
        : TestObject(other.value)
    {
    }
    TestObject(TestObject&& other) noexcept
        : TestObject(other.value)
    {
    }

public:
    static inline std::int32_t sInstanceCount = 0;

public:
    std::int32_t value = 0;
};
//------------------------------------------------------------------------------
TEST_CLASS(FixedQueueTest)
{
    using FixedQueueS32 = FixedQueue<std::int32_t, 3>;

public:
    //! 初期状態のテストです。
    TEST_METHOD(InitialState)
    {
        FixedQueueS32 queue{};

        Assert::IsTrue(queue.hasBuffer());
        Assert::IsTrue(queue.isEmpty());
        Assert::IsFalse(queue.isFull());
        Assert::AreEqual(static_cast<FixedQueueS32::SizeType>(0), queue.size());
        Assert::IsNull(queue.front());
    }

    //! enqueue / front / dequeue の基本動作テストです。
    TEST_METHOD(EnqueueDequeueBasic)
    {
        FixedQueueS32 queue{};

        queue.enqueue(10);
        Assert::IsFalse(queue.isEmpty());
        Assert::IsFalse(queue.isFull());
        Assert::AreEqual(static_cast<FixedQueueS32::SizeType>(1), queue.size());
        Assert::IsNotNull(queue.front());
        Assert::AreEqual(10, *queue.front());

        queue.enqueue(20);
        queue.enqueue(30);
        Assert::IsTrue(queue.isFull());
        Assert::AreEqual(static_cast<FixedQueueS32::SizeType>(3), queue.size());
        Assert::AreEqual(10, *queue.front()); // 先頭は最初に入れた 10

        queue.dequeue();
        Assert::AreEqual(static_cast<FixedQueueS32::SizeType>(2), queue.size());
        Assert::AreEqual(20, *queue.front()); // 次の先頭は 20

        queue.dequeue();
        queue.dequeue();
        Assert::IsTrue(queue.isEmpty());
        Assert::AreEqual(static_cast<FixedQueueS32::SizeType>(0), queue.size());
        Assert::IsNull(queue.front());
    }

    //! リングバッファのラップアラウンド（折り返し）テストです。
    TEST_METHOD(WrapAround)
    {
        FixedQueueS32 queue;

        queue.enqueue(1);
        queue.enqueue(2);
        queue.enqueue(3);

        queue.dequeue(); // 1 を削除 (head が進む)
        queue.dequeue(); // 2 を削除 (head が進む)

        Assert::AreEqual(static_cast<FixedQueueS32::SizeType>(1), queue.size());
        Assert::AreEqual(3, *queue.front());

        // tail が終端に達しているため、追加でラップアラウンドすることを確認
        queue.enqueue(4);
        queue.enqueue(5);

        Assert::IsTrue(queue.isFull());
        Assert::AreEqual(static_cast<FixedQueueS32::SizeType>(3), queue.size());

        // 格納順序が (3 -> 4 -> 5) で維持されているか確認
        Assert::AreEqual(3, *queue.front());
        queue.dequeue();

        Assert::AreEqual(4, *queue.front());
        queue.dequeue();

        Assert::AreEqual(5, *queue.front());
        queue.dequeue();

        Assert::IsTrue(queue.isEmpty());
    }

    //! 満杯（Full）時および空（Empty）時の境界条件テストです。
    TEST_METHOD(BoundaryConditions)
    {
        FixedQueue<std::int32_t, 2> queue{};

        // 空の状態での dequeue
        queue.dequeue();
        Assert::IsTrue(queue.isEmpty());

        queue.enqueue(1);
        queue.enqueue(2);
        Assert::IsTrue(queue.isFull());

        // 満杯状態での enqueue（無視されることを確認）
        queue.enqueue(3);
        Assert::IsTrue(queue.isFull());
        Assert::AreEqual(static_cast<FixedQueue<std::int32_t, 2>::SizeType>(2), queue.size());
        Assert::AreEqual(1, *queue.front());
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgo
//------------------------------------------------------------------------------