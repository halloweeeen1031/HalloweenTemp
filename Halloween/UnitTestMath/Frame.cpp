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
TEST_CLASS(Frame)
{
public:

    TEST_METHOD(DefaultConstructor_IsZero)
    {
        Framei f;
        Assert::AreEqual<int32_t>(0, f.value());
    }

    TEST_METHOD(ValueConstructor_ReturnsGivenValue)
    {
        Framei f(static_cast<Framei::ValueType>(5));
        Assert::AreEqual<int32_t>(5, f.value());
    }

    TEST_METHOD(UnaryPlus_ReturnsSame)
    {
        Framei f(3);
        auto r = +f;
        Assert::AreEqual<int32_t>(3, r.value());
    }

    TEST_METHOD(UnaryMinus_ReturnsNegated)
    {
        Framei f(3);
        auto r = -f;
        Assert::AreEqual<int32_t>(-3, r.value());
    }

    TEST_METHOD(Addition_Works)
    {
        Framei a(2);
        Framei b(3);
        auto r = a + b;
        Assert::AreEqual<int32_t>(5, r.value());
    }

    TEST_METHOD(Subtraction_Works)
    {
        Framei a(5);
        Framei b(3);
        auto r = a - b;
        Assert::AreEqual<int32_t>(2, r.value());
    }

    TEST_METHOD(PlusEqual_Works)
    {
        Framei a(2);
        Framei b(3);
        a += b;
        Assert::AreEqual<int32_t>(5, a.value());
    }

    TEST_METHOD(MinusEqual_Works)
    {
        Framei a(5);
        Framei b(3);
        a -= b;
        Assert::AreEqual<int32_t>(2, a.value());
    }

    TEST_METHOD(MultiplyByScaler_Works)
    {
        Framei a(3);
        auto r = a * 4;
        Assert::AreEqual<int32_t>(12, r.value());
    }

    TEST_METHOD(DivideByScaler_Works)
    {
        Framei a(12);
        auto r = a / 4;
        Assert::AreEqual<int32_t>(3, r.value());
    }

    TEST_METHOD(MultiplyAssign_Works)
    {
        Framei a(3);
        a *= 3;
        Assert::AreEqual<int32_t>(9, a.value());
    }

    TEST_METHOD(DivideAssign_Works)
    {
        Framei a(9);
        a /= 3;
        Assert::AreEqual<int32_t>(3, a.value());
    }

    TEST_METHOD(Literal_Fi_Works)
    {
        auto lit = 7_Fi;
        Assert::AreEqual<int32_t>(7, lit.value());
    }

    TEST_METHOD(Comparison_Works)
    {
        Framei a(1);
        Framei b(2);
        Assert::IsTrue(a < b);
        Assert::IsFalse(b < a);
        Assert::IsTrue(a <= b);
        Assert::IsTrue(b > a);
        Assert::IsTrue(b >= a);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestMath
//------------------------------------------------------------------------------