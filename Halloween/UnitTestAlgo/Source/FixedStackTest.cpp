//------------------------------------------------------------------------------
//! @file
//! @brief     FixedStack をテストします。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algo
#include "Halloween/Container/FixedStack.h"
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
TEST_CLASS(FixedStackTests)
{
public:
    //! 初期状態のテスト
    TEST_METHOD(InitialState)
    {
        FixedStack<std::int32_t, 5> stack{};

        Assert::IsTrue(stack.hasBuffer());
        Assert::IsTrue(stack.isEmpty());
        Assert::IsFalse(stack.isFull());
        Assert::IsNull(stack.top());
    }

    //! 基本動作のテスト (push, pop, top)
    TEST_METHOD(PushPopBasic)
    {
        FixedStack<std::int32_t, 3> stack{};

        // 1 つ目追加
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
        static constexpr std::size_t cCapacity = 2;
        FixedStack<std::int32_t, cCapacity> stack{};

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
        FixedStack<std::int32_t, 3> stack{};

        // 空の状態での pop（クラッシュせず安全に無視されること）
        stack.pop();
        Assert::IsTrue(stack.isEmpty());
        Assert::IsNull(stack.top());

        // 追加して全て取り出した後の過剰 pop
        stack.push(100);
        stack.pop();
        stack.pop(); // 過剰呼び出し
        Assert::IsTrue(stack.isEmpty());
        Assert::IsNull(stack.top());
    }

    //! const 参照時の top() アクセステスト
    TEST_METHOD(ConstTop)
    {
        FixedStack<std::int32_t, 1> stack{};
        stack.push(42);

        const auto& const_stack = stack;
        const auto* p_top       = const_stack.top();

        Assert::IsNotNull(p_top);
        Assert::AreEqual(42, *p_top);
    }

    //! カスタムオブジェクトの構築・破棄呼び出しテスト（RAII検証）
    TEST_METHOD(ObjectLifetime)
    {
        TestObject::sInstanceCount = 0;

        {
            FixedStack<TestObject, 3> stack{};

            stack.push(10);
            stack.push(20);
            Assert::AreEqual(2, TestObject::sInstanceCount);

            // pop による明示的破棄のテスト
            stack.pop();
            Assert::AreEqual(1, TestObject::sInstanceCount);
            Assert::AreEqual(10, stack.top()->value);
        }

        // スコープを抜けて FixedStack が破棄された後のテスト
        Assert::AreEqual(0, TestObject::sInstanceCount);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgo
//------------------------------------------------------------------------------