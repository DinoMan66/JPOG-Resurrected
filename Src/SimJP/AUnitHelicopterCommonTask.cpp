// AUnitHelicopterCommon: dropping the current task.
#include "AUnitHelicopterCommon.h"

void AUnitHelicopterCommon::ClearTask()
{
    if (!IsBusy())
        UnclaimTask();
}
