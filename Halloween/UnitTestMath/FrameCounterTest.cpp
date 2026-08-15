//------------------------------------------------------------------------------
/*! @file
 *  @brief      FrameCounter クラスをテストします。
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

#include "Halloween/Math/FrameCounter.h"
//------------------------------------------------------------------------------
using namespace halloween::math;
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
//------------------------------------------------------------------------------
namespace UnitTestMath {
//------------------------------------------------------------------------------
TEST_CLASS(FrameCounterTests)
{
public:
    TEST_METHOD(DefaultInitialization_IsZero)
    {
        FrameCounterf fc{};
        Assert::IsTrue(fc.isZero());
    }

    TEST_METHOD(ConstructorFromFrame_Behavior)
    {
        Framei f{5};
        FrameCounterf fc{f};
        Assert::IsTrue(fc.isGreaterThan(Framei{4}));
        Assert::IsTrue(fc.isLessThan(Framei{6}));
        Assert::IsTrue(fc.isGreaterThanOrEqualTo(Framei{5}));
        Assert::IsTrue(fc.isLessThanOrEqualTo(Framei{5}));
    }

    TEST_METHOD(Reset_SetsZero)
    {
        FrameCounterf fc{Framei{10}};
        fc.reset();
        Assert::IsTrue(fc.isZero());
    }

    TEST_METHOD(SetAndSub_UpdatesCount)
    {
        FrameCounterf fc{};
        fc.set(Framei{8});
        Assert::IsTrue(fc.isGreaterThan(Framei{7}));

        fc.sub(Framei{3});
        Assert::IsTrue(fc.isLessThanOrEqualTo(Framei{5}));

        fc.add(Framei{3});
        Assert::IsTrue(fc.isGreaterThanOrEqualTo(Framei{5}));
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestMath
//------------------------------------------------------------------------------