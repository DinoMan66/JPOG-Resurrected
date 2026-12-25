// AUnitHelicopterCommon: what the helicopter is doing, as text.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitHelicopterCommon.h"
#include "PPropertyValue.h"
#include "TSystem.h"

void AUnitHelicopterCommon::GetHelicopterTask(PPropertyValue& value)
{
    Thought thought = GetCurrentThought();
    value = Toshi::TSystem::GetLocale()->Get(scm_aLocaleTasks[thought]);
}

void AUnitHelicopterCommon::GetHelicopterComment(PPropertyValue& value)
{
    Thought thought = GetCurrentThought();
    value = Toshi::TSystem::GetLocale()->Get(scm_aLocaleComments[thought]);
}
