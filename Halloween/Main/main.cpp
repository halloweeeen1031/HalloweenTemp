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

    constexpr auto atk_value{u8(10) / u8(2)};

    {
        constexpr ATKu8 atk{3};
    
        constexpr auto current = atk.value();
        static_assert(current == 3);
    
        constexpr auto atk_1 = atk * 2;
        static_assert(atk_1.value() == 6);
    
        constexpr auto atk_2 = atk / 2;
        static_assert(atk_2.value() == 1);

        auto atk_3 = atk * 1.6;
        assert(atk_3.value() == 5);
    }

    return 0;
}
//------------------------------------------------------------------------------