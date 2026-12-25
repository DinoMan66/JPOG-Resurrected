// AShootingUnitComponent: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AShootingUnitComponent.h"
#include "TNewDelete.h"

extern int g_8c54c0[];

extern float g_8c49a0[];

int AShootingUnitComponent::GetWeaponConstant(const AConstantTypes::eIntConstants* const table)
{
    return GetWeaponConstant(m_eWeapon, table);
}

float AShootingUnitComponent::GetWeaponConstant(const AConstantTypes::eFloatConstants* const table)
{
    return GetWeaponConstant(m_eWeapon, table);
}
