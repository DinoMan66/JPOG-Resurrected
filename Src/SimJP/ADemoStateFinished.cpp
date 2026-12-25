// ADemoState (SimJP.exe): whether the demo has run out.
#include "AStateClasses.h"

bool ADemoState::IsFinished()
{
    return (m_unk4C & 0x100) != 0;
}
