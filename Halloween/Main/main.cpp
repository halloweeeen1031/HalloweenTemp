//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// arch
#include "RPG/ValueObject/AttackPower.h"
//------------------------------------------------------------------------------
int main(int argc, char* arg)
{
    using namespace halloween::alias;
    using namespace halloween::rpg;

    {
        constexpr AtkU8 atk{5};
    
        constexpr auto current = atk.value();
        static_assert(current == 5);
    
        constexpr auto atk_1 = atk * 2;
        static_assert(atk_1.value() == 10);
    
        constexpr auto atk_2 = atk / 2;
        static_assert(atk_2.value() == 2);

        auto atk_3 = atk * 1.6f;
        assert(atk_3.value() == 8);
    }

    return 0;
}
//------------------------------------------------------------------------------