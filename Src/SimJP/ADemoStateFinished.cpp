// ADemoState (SimJP.exe): whether the demo has run out.
#include "AStateClasses.h"

bool ADemoState::IsFinished()
{
    return (m_uiActions & 0x100) != 0;
}
