//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// arch
#include "RPG/ValueObject/HitPoint.h"
//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    using namespace halloween::alias;
    using namespace halloween::rpg;

    {
        constexpr HitPoint<u8> hp{2};

        constexpr auto current = hp.value();
        constexpr auto max     = hp.max();
        constexpr auto rate    = hp.rate();
        constexpr auto is_full = hp.isMax();
    }
    {
        constexpr auto damage  = Damage<u8>{4};
        constexpr auto hp      = HitPoint<u8>{2}.apply(damage);
        constexpr auto rate    = hp.rate();
        constexpr auto is_dead = hp.isZero();
        constexpr auto is_full = hp.isMax();
    }
    {
        constexpr auto damage  = Damage<u8>{4};
        constexpr auto hp      = HitPoint<u8>{8}.apply(damage);
        constexpr auto rate    = hp.rate();
        constexpr auto is_dead = hp.isZero();
    }
    {
        constexpr auto hp_1 = HitPoint<u8>{8};
        constexpr auto hp_2 = HitPoint<u8>{7};
        static_assert(hp_1 == hp_2 == false);
        static_assert(hp_1 != hp_2);
        static_assert(hp_1 < hp_2 == false);
        static_assert(hp_1 <= hp_2 == false);
        static_assert(hp_1 > hp_2);
        static_assert(hp_1 >= hp_2);
    }

    return 0;
}
//------------------------------------------------------------------------------