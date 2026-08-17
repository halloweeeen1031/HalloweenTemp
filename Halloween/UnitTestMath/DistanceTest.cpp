//------------------------------------------------------------------------------
//! @file
//! @brief      Distance クラスをテストします。
//! @author     Halloween
//! @copyright  (C) Halloween
//------------------------------------------------------------------------------

// math
#include "Halloween/Math/Constant.h"
#include "Halloween/Math/Distance.h"

// test
#include "CppUnitTest.h"
//------------------------------------------------------------------------------
using namespace halloween::math;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
//------------------------------------------------------------------------------
namespace UnitTestMath {
//------------------------------------------------------------------------------
TEST_CLASS(DistanceTests)
{
public:
    //---------------------------------------------------------------------
    //! 1. コンストラクタおよびゲッター
    //---------------------------------------------------------------------
    TEST_METHOD(DefaultConstructor)
    {
        constexpr Distancef d{};
        Assert::AreEqual(0.f, d.m());
        Assert::AreEqual(0.f, d.km());
        Assert::AreEqual(0.f, d.cm());
    }

    TEST_METHOD(MeterConstructor)
    {
        constexpr Distancef d{cMeterUnitTag, 100.f};
        Assert::AreEqual(100.f, d.m());
        Assert::AreEqual(0.1f, d.km(), cEpsilon<float>);
        Assert::AreEqual(10'000.f, d.cm(), cEpsilon<float>);
    }

    TEST_METHOD(KilometerConstructor)
    {
        constexpr Distancef d{cKilometerUnitTag, 2.5f};
        Assert::AreEqual(2'500.f, d.m(), cEpsilon<float>);
        Assert::AreEqual(2.5f, d.km(), cEpsilon<float>);
        Assert::AreEqual(250'000.f, d.cm(), cEpsilon<float>);
    }

    TEST_METHOD(CentimeterConstructor)
    {
        constexpr Distancef d{cCentimeterUnitTag, 150.f};
        Assert::AreEqual(1.5f, d.m(), cEpsilon<float>);
        Assert::AreEqual(0.0015f, d.km(), cEpsilon<float>);
        Assert::AreEqual(150.f, d.cm(), cEpsilon<float>);
    }

    //---------------------------------------------------------------------
    //! 2. 単項演算子 (+, -)
    //---------------------------------------------------------------------
    TEST_METHOD(UnaryOperators)
    {
        constexpr Distancef d{cMeterUnitTag, 10.f};

        constexpr Distancef pos{+d};
        Assert::AreEqual(10.f, pos.m());

        constexpr Distancef neg{-d};
        Assert::AreEqual(-10.f, neg.m());
    }

    //---------------------------------------------------------------------
    //! 3. 距離同士の四則演算 (+, -, +=, -=)
    //---------------------------------------------------------------------
    TEST_METHOD(AdditionAndSubtraction)
    {
        constexpr Distancef d1{cMeterUnitTag, 10.f};
        constexpr Distancef d2{cMeterUnitTag, 5.f};

        // 二項演算子 +
        constexpr Distancef sum{d1 + d2};
        Assert::AreEqual(15.f, sum.m());

        // 二項演算子 -
        constexpr Distancef diff{d1 - d2};
        Assert::AreEqual(5.f, diff.m());

        // 代入演算子 +=
        Distancef d3{cMeterUnitTag, 10.f};
        d3 += d2;
        Assert::AreEqual(15.f, d3.m());

        // 代入演算子 -=
        d3 -= d2;
        Assert::AreEqual(10.f, d3.m());
    }

    //---------------------------------------------------------------------
    //! 4. スカラー値との乗除算 (*, /, *=, /=)
    //---------------------------------------------------------------------
    TEST_METHOD(MultiplicationAndDivision)
    {
        constexpr Distancef d{cMeterUnitTag, 10.f};

        // 乗算 *
        constexpr Distancef mul{d * 2.5f};
        Assert::AreEqual(25.f, mul.m());

        // 除算 /
        constexpr Distancef div{d / 2.f};
        Assert::AreEqual(5.f, div.m());

        // 複合代入 *=
        Distancef d2{cMeterUnitTag, 10.f};
        d2 *= 3.f;
        Assert::AreEqual(30.f, d2.m());

        // 複合代入 /=
        d2 /= 6.f;
        Assert::AreEqual(5.f, d2.m());
    }

    //---------------------------------------------------------------------
    //! 5. 比較演算子 (<=> / ==, !=, <, <=, >, >=)
    //---------------------------------------------------------------------
    TEST_METHOD(ComparisonOperators)
    {
        constexpr Distancef d1{cMeterUnitTag, 10.f};
        constexpr Distancef d2{cMeterUnitTag, 20.f};
        constexpr Distancef d3{cMeterUnitTag, 10.f};

        Assert::IsTrue(d1 == d3);
        Assert::IsFalse(d1 == d2);

        Assert::IsTrue(d1 != d2);
        Assert::IsFalse(d1 != d3);

        Assert::IsTrue(d1 < d2);
        Assert::IsTrue(d1 <= d3);

        Assert::IsTrue(d2 > d1);
        Assert::IsTrue(d3 >= d1);
    }

    //---------------------------------------------------------------------
    // 6. ユーザー定義リテラル (_km, _m, _cm)
    //---------------------------------------------------------------------
    TEST_METHOD(UserDefinedLiterals)
    {
        constexpr auto d_km{1.5_km};
        Assert::AreEqual(1'500.f, d_km.m(), cEpsilon<float>);

        constexpr auto d_m{100._m};
        Assert::AreEqual(100.f, d_m.m());

        constexpr auto d_cm{250._cm};
        Assert::AreEqual(2.5f, d_cm.m(), cEpsilon<float>);
    }

    //---------------------------------------------------------------------
    // 7. double 型テンプレート（Distanced）
    //---------------------------------------------------------------------
    TEST_METHOD(DistancedDouble)
    {
        constexpr Distanced d{cMeterUnitTag, 123.456};
        Assert::AreEqual(123.456, d.m());
        Assert::AreEqual(0.123456, d.km(), cEpsilon<double>);
        Assert::AreEqual(12345.6, d.cm(), cEpsilon<double>);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestMath
//------------------------------------------------------------------------------