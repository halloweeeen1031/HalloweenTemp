//------------------------------------------------------------------------------
/*! @file
 *  @brief      エントリポイント
 *  @author     Halloween
 *  @copyright  (C) Halloween
 */
//------------------------------------------------------------------------------

// sdl
#include <SDLFramework/Framework.h>

// std
#include <memory>
//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    auto p_framework = std::make_unique<halloween::Framework>();
    if ( !(p_framework->initialize()) )
    {
        p_framework->shutdown();

        return -1;
    }

    p_framework->runLoop();

    p_framework->shutdown();

    return 0;
}
//------------------------------------------------------------------------------
