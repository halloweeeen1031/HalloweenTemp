//------------------------------------------------------------------------------
//! @file
//! @brief      Speed クラスをテストします。
//! @author     Halloween
//! @copyright  (C) Halloween
//------------------------------------------------------------------------------

// math
#include "Halloween/Math/Speed.h"

// test
#include "CppUnitTest.h"
//------------------------------------------------------------------------------
using namespace halloween::math;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
//------------------------------------------------------------------------------
namespace UnitTestMath {
//------------------------------------------------------------------------------
TEST_CLASS(SpeedTests)
{
public:
    TEST_METHOD(TestConstructorsAndGetters)
    {
        // デフォルトコンストラクタ（0 初期化）
        constexpr Speedf default_speed{};
        Assert::AreEqual(0.0f, default_speed.mps(), 1e-5f);

        // m/s 初期化
        constexpr Speedf mps_speed{cMeterPerSecondUnit, 10.0f};
        Assert::AreEqual(10.0f, mps_speed.mps(), 1e-5f);

        // km/h 初期化 (36 km/h = 10 m/s)
        constexpr Speedf kmph_speed{cKilometerPerHourUnit, 36.0f};
        Assert::AreEqual(10.0f, kmph_speed.mps(), 1e-4f);
        Assert::AreEqual(36.0f, kmph_speed.kmph(), 1e-4f);

        // cm/s 初期化 (1000 cm/s = 10 m/s)
        constexpr Speedf cmps_speed{cCentimeterPerSecondUnit, 1000.0f};
        Assert::AreEqual(10.0f, cmps_speed.mps(), 1e-4f);
        Assert::AreEqual(1000.0f, cmps_speed.cmps(), 1e-4f);
    }

    TEST_METHOD(TestMpf)
    {
        // 60 m/s の場合、60 FPS 基準で 1 フレームあたり 1.0 m 移動する
        constexpr Speedf speed{cMeterPerSecondUnit, 60.0f};
        Assert::AreEqual(1.0f, speed.mpf(), 1e-5f);
    }

    TEST_METHOD(TestOperators)
    {
        constexpr Speedf speed_a{cMeterPerSecondUnit, 10.0f};
        constexpr Speedf speed_b{cMeterPerSecondUnit, 5.0f};

        // スカラー乗算・除算
        constexpr Speedf mul_result{speed_a * 2.0f};
        Assert::AreEqual(20.0f, mul_result.mps(), 1e-5f);

        constexpr Speedf div_result{speed_a / 2.0f};
        Assert::AreEqual(5.0f, div_result.mps(), 1e-5f);

        // 複合代入演算子
        Speedf mutable_speed{cMeterPerSecondUnit, 10.0f};
        mutable_speed *= 3.0f;
        Assert::AreEqual(30.0f, mutable_speed.mps(), 1e-5f);

        mutable_speed /= 2.0f;
        Assert::AreEqual(15.0f, mutable_speed.mps(), 1e-5f);
    }

    TEST_METHOD(TestComparison)
    {
        constexpr Speedf speed_10{cMeterPerSecondUnit, 10.0f};
        constexpr Speedf speed_20{cMeterPerSecondUnit, 20.0f};
        constexpr Speedf speed_10_copy{cMeterPerSecondUnit, 10.0f};

        // 三方比較演算子（<=>）のテスト
        Assert::IsTrue(speed_10 < speed_20);
        Assert::IsTrue(speed_20 > speed_10);
        Assert::IsTrue(speed_10 == speed_10_copy);
        Assert::IsTrue(speed_10 <= speed_10_copy);
        Assert::IsTrue(speed_10 != speed_20);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestMath
//------------------------------------------------------------------------------