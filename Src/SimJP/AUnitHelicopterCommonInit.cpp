// AUnitHelicopterCommon::InitialiseStatic, which calls StaticGetOrders out of line (TU-split rule, MATCHING_NOTES).
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AUnitHelicopterCommon.h"
#include "TNewDelete.h"

// The named properties that the dialogs read and change.
void __stdcall AUnitHelicopterCommon::InitialiseStatic()
{
    g_8b7810.Initialise(&AUnit::ms_oAccessorTable);
    g_8b7810.AddAccessor("Task",
        static_cast<AAccessor::GetFunction>(&AUnitHelicopterCommon::GetHelicopterTask));
    g_8b7810.AddAccessor("Comment",
        static_cast<AAccessor::GetFunction>(&AUnitHelicopterCommon::GetHelicopterComment));
    StaticGetOrders();
}
