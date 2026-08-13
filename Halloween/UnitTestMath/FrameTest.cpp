//------------------------------------------------------------------------------
/*! @file
 *  @brief      Frame クラスをテストします。
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// math
#include "Halloween/Math/Frame.h"

// test
#include "CppUnitTest.h"
//------------------------------------------------------------------------------
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace halloween::math;
//------------------------------------------------------------------------------
namespace Microsoft::VisualStudio::CppUnitTestFramework {
//------------------------------------------------------------------------------
template<>
inline std::wstring ToString<halloween::math::Framei>(const halloween::math::Framei& f)
{
    return L"Frame(" + std::to_wstring(f.value()) + L")";
}
//------------------------------------------------------------------------------
} // namespace Microsoft::VisualStudio::CppUnitTestFramework
//------------------------------------------------------------------------------
namespace UnitTestMath {
//------------------------------------------------------------------------------
TEST_CLASS(FrameTests)
{
public:

    TEST_METHOD(DefaultConstructor_IsZero)
    {
        Framei f;
        Assert::IsTrue(f.isZero());
        Assert::IsTrue(f.value() == static_cast<Framei::ValueType>(0));
    }

    TEST_METHOD(Constructor_ValueStored)
    {
        Framei f(static_cast<Framei::ValueType>(5));
        Assert::IsFalse(f.isZero());
        Assert::IsTrue(f.value() == static_cast<Framei::ValueType>(5));
    }

    TEST_METHOD(UnaryPlusAndMinus)
    {
        Framei a(static_cast<Framei::ValueType>(3));
        Assert::IsTrue((+a) == a);

        Framei b = -a;
        Assert::IsTrue(b.value() == static_cast<Framei::ValueType>(-3));
    }

    TEST_METHOD(AdditionAndSubtraction)
    {
        Framei a(static_cast<Framei::ValueType>(7));
        Framei b(static_cast<Framei::ValueType>(2));

        Framei sum = a + b;
        Assert::IsTrue(sum.value() == static_cast<Framei::ValueType>(9));

        Framei diff = a - b;
        Assert::IsTrue(diff.value() == static_cast<Framei::ValueType>(5));

        a += b;
        Assert::IsTrue(a.value() == static_cast<Framei::ValueType>(9));

        a -= b;
        Assert::IsTrue(a.value() == static_cast<Framei::ValueType>(7));
    }

    TEST_METHOD(ScalarMultiplicationAndDivision)
    {
        Framei a(static_cast<Framei::ValueType>(6));

        Framei mul = a * static_cast<Framei::Scaler>(3);
        Assert::IsTrue(mul.value() == static_cast<Framei::ValueType>(18));

        Framei div = a / static_cast<Framei::Scaler>(2);
        Assert::IsTrue(div.value() == static_cast<Framei::ValueType>(3));

        a *= static_cast<Framei::Scaler>(2);
        Assert::IsTrue(a.value() == static_cast<Framei::ValueType>(12));

        a /= static_cast<Framei::Scaler>(3);
        Assert::IsTrue(a.value() == static_cast<Framei::ValueType>(4));
    }

    TEST_METHOD(ComparisonOperators)
    {
        Framei a(static_cast<Framei::ValueType>(1));
        Framei b(static_cast<Framei::ValueType>(2));

        Assert::IsTrue(a < b);
        Assert::IsTrue(b > a);
        Assert::IsTrue(a != b);

        Framei c(static_cast<Framei::ValueType>(1));
        Assert::IsTrue(a == c);
    }

    TEST_METHOD(LiteralOperators_CreateFrames)
    {
        auto f1 = 10_Fi;
        Assert::IsTrue(f1.value() == static_cast<Framei::ValueType>(10));

        auto f2 = 123_Fll;
        Assert::IsTrue(f2.value() == static_cast<Framell::ValueType>(123));

        auto f3 = 7_Fu;
        Assert::IsTrue(f3.value() == static_cast<Frameu::ValueType>(7));

        auto f4 = 9_Full;
        Assert::IsTrue(f4.value() == static_cast<Frameull::ValueType>(9));
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestMath
//------------------------------------------------------------------------------