//------------------------------------------------------------------------------
//! @file
//! @brief     Algo 型特性のテストコードです。
//! @author    Halloween
//! @copyright (C) Halloween
//------------------------------------------------------------------------------
#include "CppUnitTest.h"

// algo
#include "Halloween/Core/AlgoTypeTraits.h"
//------------------------------------------------------------------------------
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace halloween;
//------------------------------------------------------------------------------
namespace UnitTestAlgo {
//------------------------------------------------------------------------------
TEST_CLASS(AlgoTypeTraitsTest)
{
public:
    //! AddConstPointee の型変換テストです。
    TEST_METHOD(AddConstPointeeCheck)
    {
        // 1. 非 const ポインタ型 -> const ポインタ型
        static_assert(std::is_same_v<AddConstPointee<int*>, const int*>);
        static_assert(std::is_same_v<AddConstPointee<void*>, const void*>);
        static_assert(std::is_same_v<AddConstPointee<double*>, const double*>);

        // 2. 既に const ポインタ型 -> 変化なし
        static_assert(std::is_same_v<AddConstPointee<const int*>, const int*>);

        // 3. ポインタ自体が const (int* const) -> const int*
        static_assert(std::is_same_v<AddConstPointee<int* const>, const int*>);
        static_assert(std::is_same_v<AddConstPointee<const int* const>, const int*>);

        // 4. カスタムクラスに対する評価
        struct Dummy
        {
        };
        static_assert(std::is_same_v<AddConstPointee<Dummy*>, const Dummy*>);
        static_assert(std::is_same_v<AddConstPointee<const Dummy*>, const Dummy*>);

        // 5. 実行時アサートによる確認
        Assert::IsTrue(std::is_same_v<AddConstPointee<int*>, const int*>);
        Assert::IsTrue(std::is_same_v<AddConstPointee<const int*>, const int*>);
    }

    //! RemoveConstPointee の型変換テストです。
    TEST_METHOD(RemoveConstPointeeCheck)
    {
        // 1. const ポインタ型 -> 非 const ポインタ型
        static_assert(std::is_same_v<RemoveConstPointee<const int*>, int*>);
        static_assert(std::is_same_v<RemoveConstPointee<const void*>, void*>);
        static_assert(std::is_same_v<RemoveConstPointee<const double*>, double*>);

        // 2. 既に非 const ポインタ型 -> 変化なし
        static_assert(std::is_same_v<RemoveConstPointee<int*>, int*>);

        // 3. ポインタ自体が const (const int* const) -> int*
        static_assert(std::is_same_v<RemoveConstPointee<const int* const>, int*>);
        static_assert(std::is_same_v<RemoveConstPointee<int* const>, int*>);

        // 4. カスタムクラスに対する評価
        struct Dummy
        {
        };
        static_assert(std::is_same_v<RemoveConstPointee<const Dummy*>, Dummy*>);
        static_assert(std::is_same_v<RemoveConstPointee<Dummy*>, Dummy*>);

        // 5. 実行時アサートによる確認
        Assert::IsTrue(std::is_same_v<RemoveConstPointee<const int*>, int*>);
        Assert::IsTrue(std::is_same_v<RemoveConstPointee<int*>, int*>);
    }

    //! 非ポインタ型に対する動作テストです。
    TEST_METHOD(NonPointerTypeCheck)
    {
        // 非ポインタ型に対して適用した場合は、それぞれ add_const / remove_const されたポインタ型になる
        static_assert(std::is_same_v<AddConstPointee<int>, const int*>);
        static_assert(std::is_same_v<RemoveConstPointee<const int>, int*>);
        static_assert(std::is_same_v<RemoveConstPointee<int>, int*>);

        Assert::IsTrue(std::is_same_v<AddConstPointee<int>, const int*>);
        Assert::IsTrue(std::is_same_v<RemoveConstPointee<const int>, int*>);
    }

    //! 参照型に対する動作テストです。
    TEST_METHOD(ReferentTypeTraitsCheck)
    {
        // AddConstReferent
        static_assert(std::is_same_v<AddConstReferent<int&>, const int&>);
        static_assert(std::is_same_v<AddConstReferent<const int&>, const int&>);
        static_assert(std::is_same_v<AddConstReferent<int>, const int&>);

        // RemoveConstReferent
        static_assert(std::is_same_v<RemoveConstReferent<const int&>, int&>);
        static_assert(std::is_same_v<RemoveConstReferent<int&>, int&>);
        static_assert(std::is_same_v<RemoveConstReferent<const int>, int&>);

        // 実行時アサート
        Assert::IsTrue(std::is_same_v<AddConstReferent<int&>, const int&>);
        Assert::IsTrue(std::is_same_v<RemoveConstReferent<const int&>, int&>);
    }
};
//------------------------------------------------------------------------------
} // namespace UnitTestAlgo
//------------------------------------------------------------------------------