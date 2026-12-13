// AFossilHuntGround: a place where fossils can be dug up.
#include "AFossilHuntGround.h"
#include "TNewDelete.h"

extern int g_84f944;

TOSHI_DEFINE_CLASS_FUNCTIONS(AFossilHuntGround)

bool AFossilHuntGround::IsLinkedToGroundSet() const
{
    return m_bLinkedToGroundSet;
}

int AFossilHuntGround::GetUnlockCost() const
{
    return m_iUnlockCost;
}

bool AFossilHuntGround::IsUnlocked() const
{
    return m_bUnlocked;
}

bool AFossilHuntGround::IsEnabled() const
{
    return m_bEnabled;
}

Toshi::TNodeList<AFossilHuntRegion>& AFossilHuntGround::GetDigSites()
{
    return m_oDigSites;
}

Toshi::TArray<int>& AFossilHuntGround::GetOptionalDinos()
{
    return m_aOptionalDinos;
}

Toshi::TArray<int>& AFossilHuntGround::GetChosenDinos()
{
    return m_aChosenDinos;
}

Toshi::TLString AFossilHuntGround::GetDescription() const
{
    return m_oDescription;
}

const Toshi::TVector2& AFossilHuntGround::GetPosition() const
{
    return m_oPosition;
}

ADinoConstants::Location AFossilHuntGround::GetLocation() const
{
    return m_eLocation;
}

ADinoConstants::Period AFossilHuntGround::GetPeriod() const
{
    return m_ePeriod;
}

Toshi::TPCString AFossilHuntGround::GetName() const
{
    return m_oName;
}

Toshi::TGUITextureSection* AFossilHuntGround::GetBackground() const
{
    return m_pBackground;
}

void AFossilHuntGround::UndoUnlockGround()
{
    m_bUnlocked = false;
}

void AFossilHuntGround::DisableGround()
{
    m_bEnabled = false;
}

bool AFossilHuntGround::CanEnter() const
{
    if (!m_bEnabled || !m_bUnlocked)
    {
        return false;
    }
    return true;
}

void AFossilHuntGround::StartDeserialisation()
{
    g_84f944 = 0;
}
