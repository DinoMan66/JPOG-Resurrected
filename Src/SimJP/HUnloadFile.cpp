#include "HPrivateProfile.h"
#include "TMemory.h"

char* g_84b380;
char g_84b300[0x80];

void __stdcall HUnloadFile()
{
    tfree(g_84b380);
    g_84b380 = 0;
    g_84b300[0] = 0;
}
