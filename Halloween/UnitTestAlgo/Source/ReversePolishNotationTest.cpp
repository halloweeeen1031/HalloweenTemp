//------------------------------------------------------------------------------
//! @file
//! @brief     ReversePolishNotation クラスのテストコードです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algo
#include "Halloween/Algorithm/ReversePolishNotation.h"
//------------------------------------------------------------------------------
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace halloween::algorithm;
//------------------------------------------------------------------------------
namespace UnitTestAlgorithm {
//------------------------------------------------------------------------------
TEST_CLASS(ReversePolishNotationTest)
{
public:
    //! 単一のオペランド追加と評価のテストです。
    TEST_METHOD(SingleOperandCheck)
    {
        ReversePolishNotation rpn{10};
        rpn.push('5');

        const auto result = rpn.evaluate();
        Assert::IsTrue(result.has_value());
        Assert::AreEqual('5', result->get());
    }

    //! 基本的な加算（3 4 + -> 7）のテストです。
    TEST_METHOD(AdditionCheck)
    {
        ReversePolishNotation rpn{10};
        rpn.push('3');
        rpn.push('4');
        rpn.push('+');

        const auto result = rpn.evaluate();
        Assert::IsTrue(result.has_value());
        Assert::AreEqual('7', result->get());
    }

    //! 基本的な減算（8 3 - -> 5）のテストです。
    TEST_METHOD(SubtractionCheck)
    {
        ReversePolishNotation rpn{10};
        rpn.push('8');
        rpn.push('3');
        rpn.push('-');

        const auto result = rpn.evaluate();
        Assert::IsTrue(result.has_value());
        Assert::AreEqual('5', result->get());
    }

    //! 基本的な乗算（2 4 * -> 8）のテストです。
    TEST_METHOD(MultiplicationCheck)
    {
        ReversePolishNotation rpn{10};
        rpn.push('2');
        rpn.push('4');
        rpn.push('*');

        const auto result = rpn.evaluate();
        Assert::IsTrue(result.has_value());
        Assert::AreEqual('8', result->get());
    }

    //! 基本的な除算（8 2 / -> 4）のテストです。
    TEST_METHOD(DivisionCheck)
    {
        ReversePolishNotation rpn{10};
        rpn.push('8');
        rpn.push('2');
        rpn.push('/');

        const auto result = rpn.evaluate();
        Assert::IsTrue(result.has_value());
        Assert::AreEqual('4', result->get());
    }

    //! 複合式（5 1 2 + 1 * + 3 - -> 5 + ((1 + 2) * 1) - 3 = 5）のテストです。
    TEST_METHOD(ComplexExpressionCheck)
    {
        // 逆ポーランド記法: 5 1 2 + 1 * + 3 -
        // 1. push 5
        // 2. push 1
        // 3. push 2
        // 4. '+' -> 1 + 2 = 3 (スタック: 5, 3)
        // 5. push 1
        // 6. '*' -> 3 * 1 = 3 (スタック: 5, 3)
        // 7. '+' -> 5 + 3 = 8 (スタック: 8)
        // 8. push 3
        // 9. '-' -> 8 - 3 = 5 (スタック: 5)
        ReversePolishNotation rpn{20};
        rpn.push('5');
        rpn.push('1');
        rpn.push('2');
        rpn.push('+');
        rpn.push('1');
        rpn.push('*');
        rpn.push('+');
        rpn.push('3');
        rpn.push('-');

        const auto result = rpn.evaluate();
        Assert::IsTrue(result.has_value());
        Assert::AreEqual('5', result->get());
    }

    //! 0 除算発生時に評価が失敗（nullopt）することのテストです。
    TEST_METHOD(DivisionByZeroCheck)
    {
        ReversePolishNotation rpn{10};
        rpn.push('5');
        rpn.push('0');
        rpn.push('/');

        const auto result = rpn.evaluate();
        Assert::IsFalse(result.has_value());
    }

    //! スタックアンダーフロー（オペランド不足での演算子入力）のテストです。
    TEST_METHOD(StackUnderflowCheck)
    {
        ReversePolishNotation rpn{10};
        rpn.push('3');
        rpn.push('+'); // オペランドが1つしかない状態で '+' を入れても無視されること

        const auto result = rpn.evaluate();
        Assert::IsTrue(result.has_value());
        Assert::AreEqual('3', result->get()); // 演算されず最初の '3' が残るべき
    }

    //! 無効なトークンが無視されることのテストです。
    TEST_METHOD(InvalidTokenCheck)
    {
        ReversePolishNotation rpn{10};
        rpn.push('5');
        rpn.push('a'); // 無効な文字

        const auto result = rpn.evaluate();
        Assert::IsTrue(result.has_value());
        Assert::AreEqual('5', result->get());
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgorithm
//------------------------------------------------------------------------------