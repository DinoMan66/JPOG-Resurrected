// AUnitHelicopterCommon: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AUnitHelicopterCommon.h"

void AUnitHelicopterCommon::CmdRemoveUserControl()
{
    m_unk110 = false;
    ClearBusyFlag();
    m_iControlState = 0;
}
