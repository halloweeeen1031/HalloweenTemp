//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

#include "RPG/ValueObject/HitPoint.h"
#include "RPG/ValueObject/Damage.h"
//------------------------------------------------------------------------------
int main(int argc, char* arg)
{
    using namespace halloween::rpg;
    {
        constexpr DmgU16 damage{100};
        constexpr HPU16 hp{200};
        constexpr auto zero_hp = hp - damage * 3;
        constexpr auto remain_hp = hp - damage * 1.5;
    }

    return 0;
}
//------------------------------------------------------------------------------