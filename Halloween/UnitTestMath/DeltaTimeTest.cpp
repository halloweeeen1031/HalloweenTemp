//------------------------------------------------------------------------------
/*! @file
 *  @brief      DeltaTime クラスをテストします。
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// math
#include "Halloween/Math/DeltaTime.h"

// test
#include "CppUnitTest.h"
//------------------------------------------------------------------------------
using namespace halloween::math;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
//------------------------------------------------------------------------------
namespace UnitTestMath {
//------------------------------------------------------------------------------
TEST_CLASS(DeltaTimeTests)
{
public:
    TEST_METHOD(SecondsConstructor_And_Getters)
    {
        DeltaTimef dt{0.5f};
        Assert::AreEqual(0.5f, dt.seconds(), 1e-6f);
        Assert::AreEqual(500.f, dt.milliSeconds(), 1e-6f);
        Assert::AreEqual(500'000.f, dt.microSeconds(), 1e-3f);
        Assert::AreEqual(500'000'000.f, dt.nanoSeconds(), 1.f);
    }

    TEST_METHOD(ZeroSeconds)
    {
        DeltaTimef dt{0.0f};
        Assert::AreEqual(0.f, dt.seconds(), 1e-6f);
        Assert::AreEqual(0.f, dt.milliSeconds(), 1e-6f);
        Assert::AreEqual(0.f, dt.microSeconds(), 1e-6f);
        Assert::AreEqual(0.f, dt.nanoSeconds(), 1e-6f);
    }

    TEST_METHOD(Precision_WithDouble)
    {
        DeltaTimed dt{0.000123456};
        Assert::AreEqual(0.000123456, dt.seconds(), 1e-12);
        Assert::AreEqual(0.123456, dt.milliSeconds(), 1e-9);
        Assert::AreEqual(123.456, dt.microSeconds(), 1e-6);
        Assert::AreEqual(123456.0, dt.nanoSeconds(), 1e-3);
    }

    TEST_METHOD(Constructor_From_MilliSeconds_Tag)
    {
        DeltaTimef dt{cMilliSecondUnitTag, 1000, 1500};
        Assert::AreEqual(0.5f, dt.seconds(), 1e-6f);
        Assert::AreEqual(500.f, dt.milliSeconds(), 1e-6f);
    }

    TEST_METHOD(Constructor_From_MicroSeconds_Tag)
    {
        DeltaTimef dt{cMicroSecondUnitTag, 1'000'000, 1'500'000};
        Assert::AreEqual(0.5f, dt.seconds(), 1e-9f);
        Assert::AreEqual(500'000.f, dt.microSeconds(), 1e-3f);
    }

    TEST_METHOD(Constructor_From_NanoSeconds_Tag)
    {
        DeltaTimef dt{cNanoSecondUnitTag, 1'000'000'000LL, 1'500'000'000LL};
        Assert::AreEqual(0.5f, dt.seconds(), 1e-9f);
        Assert::AreEqual(500'000'000.f, dt.nanoSeconds(), 1e-3f);
    }

    TEST_METHOD(Constructor_From_FrameTime)
    {
        FrameTimef prev{cSecondUnitTag, 1.0f};
        FrameTimef curr{cSecondUnitTag, 1.5f};
        DeltaTimef dt{prev, curr};
        Assert::AreEqual(0.5f, dt.seconds(), 1e-6f);
        Assert::AreEqual(500.f, dt.milliSeconds(), 1e-6f);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestMath
//------------------------------------------------------------------------------