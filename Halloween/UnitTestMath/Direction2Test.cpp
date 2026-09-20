//------------------------------------------------------------------------------
//! @file
//! @brief      Direction2 クラスをテストします。
//! @author     Halloween
//! @copyright  (C) Halloween
//------------------------------------------------------------------------------

// math
#include "Halloween/Math/Direction2.h"

// test
#include "CppUnitTest.h"
//------------------------------------------------------------------------------
using namespace halloween::math;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
//------------------------------------------------------------------------------
namespace UnitTestMath {
//------------------------------------------------------------------------------
TEST_CLASS(Direction2Tests)
{
public:
    TEST_METHOD(TestStaticDirections)
    {
        // Up, Down, Right, Left の検証
        const Direction2f up{Direction2f::Up()};
        Assert::AreEqual(0.0f, up.value().x, 1e-5f);
        Assert::AreEqual(1.0f, up.value().y, 1e-5f);

        const Direction2f down{Direction2f::Down()};
        Assert::AreEqual(0.0f, down.value().x, 1e-5f);
        Assert::AreEqual(-1.0f, down.value().y, 1e-5f);

        const Direction2f right{Direction2f::Right()};
        Assert::AreEqual(1.0f, right.value().x, 1e-5f);
        Assert::AreEqual(0.0f, right.value().y, 1e-5f);

        const Direction2f left{Direction2f::Left()};
        Assert::AreEqual(-1.0f, left.value().x, 1e-5f);
        Assert::AreEqual(0.0f, left.value().y, 1e-5f);
    }

    TEST_METHOD(TestConstructorsAndNormalization)
    {
        // デフォルトコンストラクタ
        constexpr Direction2f default_dir{};
        Assert::AreEqual(0.0f, default_dir.value().x, 1e-5f);
        Assert::AreEqual(0.0f, default_dir.value().y, 1e-5f);

        // (x, y) 指定（(3, 4) が正規化されて (0.6, 0.8) になることを検証）
        const Direction2f xy_dir{3.0f, 4.0f};
        Assert::AreEqual(0.6f, xy_dir.value().x, 1e-5f);
        Assert::AreEqual(0.8f, xy_dir.value().y, 1e-5f);

        // Vector2 指定
        const Vector2f vec{0.0f, 10.0f};
        const Direction2f vec_dir{vec};
        Assert::AreEqual(0.0f, vec_dir.value().x, 1e-5f);
        Assert::AreEqual(1.0f, vec_dir.value().y, 1e-5f);

        // Position2 (from, to) 指定
        const Position2f from_pos{1.0f, 1.0f};
        const Position2f to_pos{4.0f, 5.0f}; // 差分ベクトル (3, 4) -> 正規化後 (0.6, 0.8)
        const Direction2f pos_dir{from_pos, to_pos};
        Assert::AreEqual(0.6f, pos_dir.value().x, 1e-5f);
        Assert::AreEqual(0.8f, pos_dir.value().y, 1e-5f);
    }

    TEST_METHOD(TestUnaryOperators)
    {
        const Direction2f dir{Direction2f::Up()};

        // 単項 + 演算子
        const Direction2f plus_dir{+dir};
        Assert::AreEqual(0.0f, plus_dir.value().x, 1e-5f);
        Assert::AreEqual(1.0f, plus_dir.value().y, 1e-5f);

        // 単項 - 演算子（反転）
        const Direction2f minus_dir{-dir};
        Assert::AreEqual(0.0f, minus_dir.value().x, 1e-5f);
        Assert::AreEqual(-1.0f, minus_dir.value().y, 1e-5f);
    }

    TEST_METHOD(TestEqualityOperator)
    {
        const Direction2f dir_a{3.0f, 4.0f};
        const Direction2f dir_b{6.0f, 8.0f}; // 正規化結果は同一 (0.6, 0.8)
        const Direction2f dir_c{Direction2f::Up()};

        Assert::IsTrue(dir_a == dir_b);
        Assert::IsFalse(dir_a == dir_c);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestMath
//------------------------------------------------------------------------------