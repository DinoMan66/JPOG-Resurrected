// AHatcheryComponent: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_STRING_ASSIGN_NOT_INLINED   // MATCHING_NOTES #21
#include "AHatcheryComponent.h"
#include "PPropertyValue.h"
#include "ADinoInfo.h"
#include "APlayerInfo.h"

extern APlayerInfo* g_85004c;
#include "TNewDelete.h"

void AHatcheryComponent::GetCurrentDinoType(PPropertyValue& value)
{
    const ADinoInfo* info = GetCurrentDinoInfo();
    if (info != 0)
    {
        value = info->GetScreenName();
    }
    else
    {
        value = Toshi::TLString();
    }
}
