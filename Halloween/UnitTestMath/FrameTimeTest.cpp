//------------------------------------------------------------------------------
/*! @file
*  @brief      FrameTime クラスをテストします。
*  @author     Halloween
*  @copyright  (C) Halloween
*/
//------------------------------------------------------------------------------

// math
#include "Halloween/Math/FrameTime.h"

// test
#include "CppUnitTest.h"
//------------------------------------------------------------------------------
using namespace halloween::math;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
//------------------------------------------------------------------------------
namespace UnitTestMath {
//------------------------------------------------------------------------------
TEST_CLASS(FrameTimeTests)
{
public:
    TEST_METHOD(DefaultConstructor_IsOneOverBaseFPS)
    {
        FrameTimef ft{};
        float expected = 1.f / FrameTimef::cBaseFPS;
        Assert::AreEqual(expected, ft.seconds(), 1e-6f);
    }

    TEST_METHOD(Constructor_FromSeconds)
    {
        FrameTimef ft{cSecondUnitTag, 0.5f};
        Assert::AreEqual(0.5f, ft.seconds(), 1e-6f);
    }

    TEST_METHOD(Constructor_FromIntegralFPS)
    {
        FrameTimef ft30{30};
        Assert::AreEqual(1.f / 30.f, ft30.seconds(), 1e-6f);
    }

    TEST_METHOD(UnaryOperators)
    {
        FrameTimef ft{cSecondUnitTag, 0.1234f};
        auto p = +ft;
        auto n = -ft;
        Assert::AreEqual(ft.seconds(), p.seconds(), 1e-6f);
        Assert::AreEqual(-(ft.seconds()), n.seconds(), 1e-6f);
    }

    TEST_METHOD(AddSubtractAndAssignOperators)
    {
        FrameTimef a{cSecondUnitTag, 0.1f};
        FrameTimef b{cSecondUnitTag, 0.2f};

        auto c = a + b;
        Assert::AreEqual(0.3f, c.seconds(), 1e-6f);

        a += b;
        Assert::AreEqual(0.3f, a.seconds(), 1e-6f);

        auto d = b - FrameTimef(cSecondUnitTag, 0.05f);
        Assert::AreEqual(0.15f, d.seconds(), 1e-6f);

        b -= FrameTimef(cSecondUnitTag, 0.05f);
        Assert::AreEqual(0.15f, b.seconds(), 1e-6f);
    }

    TEST_METHOD(MultiplyWithFrame)
    {
        FrameTimef ft{cSecondUnitTag, 1.f / 60.f};
        Framei frames{30};
        float result = (ft * frames);
        Assert::AreEqual(0.5f, result, 1e-6f);
    }

    TEST_METHOD(ComparisonOperators)
    {
        FrameTimef small{cSecondUnitTag, 0.05f};
        FrameTimef large{cSecondUnitTag, 0.2f};

        Assert::IsTrue(small < large);
        Assert::IsTrue(large > small);
        Assert::IsTrue(small == small);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestMath
//------------------------------------------------------------------------------