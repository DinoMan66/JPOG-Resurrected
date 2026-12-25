// Hatchery, its power box, and the jeep.
#include "UnitsClasses.h"

AUnitHatchery::AUnitHatchery()
{
}

AUnitHatchery::~AUnitHatchery()
{
}

bool AUnitHatchery::OnCreate()
{
    AUnitBuilding::OnCreate();
    return true;
}

void AUnitHatchery::OnDestroy()
{
    AUnitBuilding::OnDestroy();
}

void AUnitHatchery::OnPostCreate()
{
    AVisibleUnit::OnPostCreate();
    CreatePowerBoxUnit();
}

bool AUnitHatchery::IsSerialiseable()
{
    return true;
}

void AUnitHatchery::InitUIFlags(bool)
{
}

AUnitHatcheryPowerBox::AUnitHatcheryPowerBox()
{
}

AUnitHatcheryPowerBox::~AUnitHatcheryPowerBox()
{
}

bool AUnitHatcheryPowerBox::IsSerialiseable()
{
    return true;
}

AUnitJeep::AUnitJeep()
{
}

AUnitJeep::~AUnitJeep()
{
}

void AUnitJeep::GetSceneGraphType(bool& flag, int& type)
{
    flag = true;
    type = 0;
}

AUnitCleanerDialog::AUnitCleanerDialog()
    : AUnitStaffDialog("AUnitCleanerDialog")
{
}

AUnitCleanerDialog::~AUnitCleanerDialog()
{
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitHatchery)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitHatcheryPowerBox)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitJeep)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitCleanerDialog)
