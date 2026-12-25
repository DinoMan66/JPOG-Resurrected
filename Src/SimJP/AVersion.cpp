// AVersion: the version of the game.
#include "AVersion.h"

unsigned int __stdcall AVersion::GetVersionNumber()
{
    return 0x140003;
}

const char* __stdcall AVersion::GetVersionString()
{
    return "v 24";
}
