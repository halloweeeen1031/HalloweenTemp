//------------------------------------------------------------------------------
//! @file
//! @brief     Queue のテストコードです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algo
#include "Halloween/Container/DynamicQueue.h"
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
TEST_CLASS(DynamicQueueTest)
{
public:
    //! 初期状態と動的確保・解放のテストです。
    TEST_METHOD(InitialAndAllocate)
    {
        DynamicQueue<std::int32_t> queue;

        Assert::IsFalse(queue.hasBuffer());
        Assert::IsTrue(queue.isEmpty());

        queue.allocate(3);
        Assert::IsTrue(queue.hasBuffer());
        Assert::IsTrue(queue.isEmpty());

        queue.free();
        Assert::IsFalse(queue.hasBuffer());
    }

    //! 動的キューのライフサイクル（RAII）テストです。
    TEST_METHOD(ObjectLifetime)
    {
        TestObject::sInstanceCount = 0;

        {
            DynamicQueue<TestObject> queue{2};

            queue.enqueue(100);
            queue.enqueue(200);

            Assert::AreEqual(2, TestObject::sInstanceCount);

            // dequeue による個別破棄の確認
            queue.dequeue();
            Assert::AreEqual(1, TestObject::sInstanceCount);
            Assert::AreEqual(200, queue.front()->value);
        }

        // スコープ終了に伴う残り要素およびバッファの破棄確認
        Assert::AreEqual(0, TestObject::sInstanceCount);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgo
//------------------------------------------------------------------------------