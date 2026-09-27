//------------------------------------------------------------------------------
//! @file
//! @brief     DynamicStack をテストします。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algo
#include "Halloween/Container/DynamicStack.h"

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
TEST_CLASS(DynamicStackTest)
{
public:
    //! 初期状態のテストです。
    TEST_METHOD(InitialState)
    {
        DynamicStack<std::int32_t> stack{};

        Assert::IsFalse(stack.hasBuffer());
        Assert::IsTrue(stack.isEmpty());
        Assert::IsFalse(stack.isFull());
        Assert::IsNull(stack.top());
    }

    //! バッファ確保と解放のテストです。
    TEST_METHOD(AllocateAndFree)
    {
        DynamicStack<std::int32_t> stack{};

        stack.allocate(5);
        Assert::IsTrue(stack.hasBuffer());
        Assert::IsTrue(stack.isEmpty());
        Assert::IsFalse(stack.isFull());

        stack.push(100);
        Assert::IsFalse(stack.isEmpty());

        stack.free();
        Assert::IsFalse(stack.hasBuffer());
        Assert::IsTrue(stack.isEmpty());
        Assert::IsNull(stack.top());
    }

    //! 基本動作のテスト (push, pop, top)
    TEST_METHOD(PushPopBasic)
    {
        DynamicStack<std::int32_t> stack{};
        stack.allocate(3);

        // 1つ目追加
        stack.push(10);
        Assert::IsFalse(stack.isEmpty());
        Assert::IsFalse(stack.isFull());
        Assert::IsNotNull(stack.top());
        Assert::AreEqual(10, *(stack.top()));

        // 2つ目追加
        stack.push(20);
        Assert::AreEqual(20, *(stack.top()));

        // 1つ取り出す
        stack.pop();
        Assert::AreEqual(10, *(stack.top()));

        // 最後の1つを取り出す
        stack.pop();
        Assert::IsTrue(stack.isEmpty());
        Assert::IsNull(stack.top());
    }

    //! 満杯状態の挙動テスト
    TEST_METHOD(FullBoundary)
    {
        constexpr std::size_t cCapacity = 2;
        DynamicStack<std::int32_t> stack;
        stack.allocate(cCapacity);

        stack.push(1);
        stack.push(2);

        Assert::IsTrue(stack.isFull());
        Assert::AreEqual(2, *(stack.top()));

        // 満杯状態での push（無視されることを確認）
        stack.push(3);
        Assert::IsTrue(stack.isFull());
        Assert::AreEqual(2, *(stack.top()));
    }

    //! 空状態の pop 呼び出し安全性テスト
    TEST_METHOD(PopUnderflow)
    {
        DynamicStack<std::int32_t> stack{};
        stack.allocate(3);

        // 未割り当ておよび空の状態での pop
        stack.pop();
        Assert::IsTrue(stack.isEmpty());
        Assert::IsNull(stack.top());

        // 追加して全て取り出した後の過剰 pop
        stack.push(100);
        stack.pop();
        stack.pop();
        Assert::IsTrue(stack.isEmpty());
        Assert::IsNull(stack.top());
    }

    //! const 参照時の top() アクセステスト
    TEST_METHOD(ConstTop)
    {
        DynamicStack<std::int32_t> stack{};
        stack.allocate(3);
        stack.push(42);

        const auto&         const_stack = stack;
        const std::int32_t* p_top       = const_stack.top();

        Assert::IsNotNull(p_top);
        Assert::AreEqual(42, *p_top);
    }

    //! カスタムオブジェクトの構築・破棄呼び出しテスト（RAII検証）
    TEST_METHOD(ObjectLifetime)
    {
        TestObject::sInstanceCount = 0;

        {
            DynamicStack<TestObject> stack{};
            stack.allocate(3);

            stack.push(10);
            stack.push(20);
            Assert::AreEqual(2, TestObject::sInstanceCount);

            // pop による明示的破棄のテスト
            stack.pop();
            Assert::AreEqual(1, TestObject::sInstanceCount);
            Assert::AreEqual(10, stack.top()->value);

            // free 呼び出しによる一括破棄のテスト
            stack.push(30);
            Assert::AreEqual(2, TestObject::sInstanceCount);
            stack.free();
            Assert::AreEqual(0, TestObject::sInstanceCount);
        }

        // デストラクタ経由の破棄テスト
        {
            DynamicStack<TestObject> stack;
            stack.allocate(3);
            stack.push(100);
            Assert::AreEqual(1, TestObject::sInstanceCount);
        }
        Assert::AreEqual(0, TestObject::sInstanceCount);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgo
//------------------------------------------------------------------------------