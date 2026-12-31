// AAnimBreakpoint: what happens at the breakpoint.
#define AANIMBREAKPOINT_SETBPDATA_INLINED
#include "AAnimBreakpoint.h"
#include "AActiveUnit.h"

void AAnimBreakpoint::ExecuteCallback(AVisibleUnit& unit)
{
    (unit.*m_oCallback.m_pFunction)(this);
}
