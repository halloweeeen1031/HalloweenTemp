//------------------------------------------------------------------------------
//! @file
//! @brief     OperatorChar クラスのテストコードです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algorithm
#include "Halloween/Algorithm/OperatorChar.h"

//------------------------------------------------------------------------------
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace halloween::algorithm;
//------------------------------------------------------------------------------
namespace UnitTestAlgorithm {
//------------------------------------------------------------------------------
TEST_CLASS(OperatorCharTest)
{
public:
    //! @brief 各演算子文字（+, -, *, /）の判定テストです。
    TEST_METHOD(OperatorIdentificationCheck)
    {
        // 1. 加算演算子 '+' のテスト
        constexpr OperatorChar op_plus{'+'};
        Assert::IsTrue(op_plus.isAddition());
        Assert::IsFalse(op_plus.isSubtraction());
        Assert::IsFalse(op_plus.isMultiplication());
        Assert::IsFalse(op_plus.isDivision());

        // 2. 減算演算子 '-' のテスト
        constexpr OperatorChar op_minus{'-'};
        Assert::IsFalse(op_minus.isAddition());
        Assert::IsTrue(op_minus.isSubtraction());
        Assert::IsFalse(op_minus.isMultiplication());
        Assert::IsFalse(op_minus.isDivision());

        // 3. 乗算演算子 '*' のテスト
        constexpr OperatorChar op_mul{'*'};
        Assert::IsFalse(op_mul.isAddition());
        Assert::IsFalse(op_mul.isSubtraction());
        Assert::IsTrue(op_mul.isMultiplication());
        Assert::IsFalse(op_mul.isDivision());

        // 4. 除算演算子 '/' のテスト
        constexpr OperatorChar op_div{'/'};
        Assert::IsFalse(op_div.isAddition());
        Assert::IsFalse(op_div.isSubtraction());
        Assert::IsFalse(op_div.isMultiplication());
        Assert::IsTrue(op_div.isDivision());
    }

    //! @brief コンパイル時（constexpr）における評価テストです。
    TEST_METHOD(CompileTimeEvaluationCheck)
    {
        static_assert([]() {
            constexpr OperatorChar op{'+'};
            return op.isAddition();
        }());
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgorithm
//------------------------------------------------------------------------------