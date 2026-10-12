//------------------------------------------------------------------------------
//! @file
//! @brief     OperandChar クラスのテストコードです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algorithm
#include "Halloween/Algorithm/OperandChar.h"
//------------------------------------------------------------------------------
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace halloween::algorithm;
//------------------------------------------------------------------------------
namespace UnitTestAlgorithm {
//------------------------------------------------------------------------------
TEST_CLASS(OperandCharTest)
{
public:
    //! コンストラクタおよび基本初期化のテストです。
    TEST_METHOD(ConstructorCheck)
    {
        // デフォルトコンストラクタ（最小値 '0' で初期化されること）
        constexpr OperandChar default_op{};

        // 有効範囲内の文字での初期化（'0' ～ '9'）
        constexpr OperandChar op_zero{'0'};
        constexpr OperandChar op_nine{'9'};
        constexpr OperandChar op_five{'5'};

        // 範囲外のためエラー
        // constexpr OperandChar op_five{'A'};

        // コンパイルエラーなく初期化できることの確認
        Assert::IsTrue(true);
    }

    //! 四則演算（加算）のテストです。
    TEST_METHOD(AdditionCheck)
    {
        constexpr OperandChar op_2{'2'};
        constexpr OperandChar op_3{'3'};
        constexpr OperandChar op_8{'8'};

        // 2 + 3 = 5 (有効範囲内)
        constexpr auto result1 = op_2 + op_3;
        Assert::IsTrue(result1.has_value());

        // 2 + 8 = 10 (範囲外：'9' を超えるため nullopt になるべき)
        constexpr auto result2 = op_2 + op_8;
        Assert::IsFalse(result2.has_value());
    }

    //! 四則演算（減算）のテストです。
    TEST_METHOD(SubtractionCheck)
    {
        constexpr OperandChar op_5{'5'};
        constexpr OperandChar op_2{'2'};
        constexpr OperandChar op_7{'7'};

        // 5 - 2 = 3 (有効範囲内)
        constexpr auto result1 = op_5 - op_2;
        Assert::IsTrue(result1.has_value());

        // 5 - 7 = -2 (範囲外：0 未満になるため nullopt になるべき)
        constexpr auto result2 = op_5 - op_7;
        Assert::IsFalse(result2.has_value());
    }

    //! 四則演算（乗算）のテストです。
    TEST_METHOD(MultiplicationCheck)
    {
        constexpr OperandChar op_2{'2'};
        constexpr OperandChar op_3{'3'};
        constexpr OperandChar op_4{'4'};

        // 2 * 3 = 6 (有効範囲内)
        constexpr auto result1 = op_2 * op_3;
        Assert::IsTrue(result1.has_value());

        // 3 * 4 = 12 (範囲外：9 を超えるため nullopt)
        constexpr auto result2 = op_3 * op_4;
        Assert::IsFalse(result2.has_value());
    }

    //! 四則演算（除算および 0 除算対策）のテストです。
    TEST_METHOD(DivisionCheck)
    {
        constexpr OperandChar op_6{'6'};
        constexpr OperandChar op_2{'2'};
        constexpr OperandChar op_0{'0'};

        // 6 / 2 = 3 (有効範囲内)
        constexpr auto result1 = op_6 / op_2;
        Assert::IsTrue(result1.has_value());

        // 0 除算のテスト（nullopt が返るべき）
        constexpr auto result_div_zero = op_6 / op_0;
        Assert::IsFalse(result_div_zero.has_value());
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgorithm
//------------------------------------------------------------------------------