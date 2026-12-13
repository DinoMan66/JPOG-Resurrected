// Dinosaur unit classes that add only boilerplate on top of AUnitDinosaur.
#include "UnitsClasses.h"

AUnitAlberto::AUnitAlberto()
{
}

AUnitAlberto::~AUnitAlberto()
{
}

bool AUnitAlberto::OnCreate()
{
    m_unk164 |= 0x10002000;
    return AUnitDinosaur::OnCreate();
}

AUnitCerato::AUnitCerato()
{
}

AUnitCerato::~AUnitCerato()
{
}

bool AUnitCerato::OnCreate()
{
    m_unk164 |= 0x2000;
    return AUnitDinosaur::OnCreate();
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitAlberto)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitCerato)
