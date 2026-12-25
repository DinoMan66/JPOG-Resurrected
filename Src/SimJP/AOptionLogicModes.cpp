// AOptionLogic: looking up a screen mode.
#include "AOptionLogic.h"

bool AOptionLogic::ModeExists(unsigned int a, unsigned int b, unsigned int c)
{
    unsigned int mode;
    for (mode = 0; mode < s_ui32ModeCount; mode++)
    {
        if (s_aEnumeratedModeArray[mode].m_unk00 == a && s_aEnumeratedModeArray[mode].m_unk04 == b && s_aEnumeratedModeArray[mode].m_unk08 == c)
        {
            break;
        }
    }
    if (mode == s_ui32ModeCount)
    {
        return false;
    }
    return true;
}
