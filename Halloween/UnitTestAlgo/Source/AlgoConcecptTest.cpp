//------------------------------------------------------------------------------
//! @file
//! @brief     Pointee コンセプト（NonConstPointee / ConstPointee）のテストコードです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algo
#include "Halloween/Core/AlgoConcept.h"
//------------------------------------------------------------------------------
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace halloween;
//------------------------------------------------------------------------------
namespace UnitTestAlgo {
//------------------------------------------------------------------------------
TEST_CLASS(AlgoConceptTest)
{
public:
    //! コンパイル時における Pointee コンセプトの型判定テストです。
    TEST_METHOD(CompileTimeCheck)
    {
        // 1. 指す先が非 const のポインタ型
        static_assert(NonConstPointee<int*>);
        static_assert(!ConstPointee<int*>);

        static_assert(NonConstPointee<void*>);
        static_assert(!ConstPointee<void*>);

        // 2. ポインタ自体が const であっても、指す先が非 const の場合
        static_assert(NonConstPointee<int* const>);
        static_assert(!ConstPointee<int* const>);

        // 3. 指す先が const のポインタ型
        static_assert(!NonConstPointee<const int*>);
        static_assert(ConstPointee<const int*>);

        static_assert(!NonConstPointee<const void*>);
        static_assert(ConstPointee<const void*>);

        // 4. ポインタ自体・指す先の両方が const の場合
        static_assert(!NonConstPointee<const int* const>);
        static_assert(ConstPointee<const int* const>);

        // 5. ポインタ型ではない型（両方 false）
        static_assert(!NonConstPointee<int>);
        static_assert(!ConstPointee<int>);

        static_assert(!NonConstPointee<const int>);
        static_assert(!ConstPointee<const int>);

        static_assert(!NonConstPointee<int&>);
        static_assert(!ConstPointee<int&>);

        static_assert(!NonConstPointee<const int&>);
        static_assert(!ConstPointee<const int&>);
    }

    //! ユーザー定義型・クラスに対する判定テストです。
    TEST_METHOD(CustomClassCheck)
    {
        struct Dummy
        {
        };

        // 非 const オブジェクトへのポインタ
        static_assert(NonConstPointee<Dummy*>);
        static_assert(!ConstPointee<Dummy*>);

        static_assert(NonConstPointee<Dummy* const>);
        static_assert(!ConstPointee<Dummy* const>);

        // const オブジェクトへのポインタ
        static_assert(!NonConstPointee<const Dummy*>);
        static_assert(ConstPointee<const Dummy*>);

        static_assert(!NonConstPointee<const Dummy* const>);
        static_assert(ConstPointee<const Dummy* const>);
    }

    //! 実行時アサートによる確認テストです。
    TEST_METHOD(RuntimeCheck)
    {
        // NonConstPointee
        Assert::IsTrue(NonConstPointee<int*>);
        Assert::IsTrue(NonConstPointee<int* const>);
        Assert::IsFalse(NonConstPointee<const int*>);

        // ConstPointee
        Assert::IsTrue(ConstPointee<const int*>);
        Assert::IsTrue(ConstPointee<const int* const>);
        Assert::IsFalse(ConstPointee<int*>);

        // 非ポインタ型
        Assert::IsFalse(NonConstPointee<int>);
        Assert::IsFalse(ConstPointee<int>);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgo
//------------------------------------------------------------------------------