// ATerritoryDecalUpdate: fades the decals of a territory in and out.
#include "AUnitTerritory.h"
#include "ATerritoryDecalUpdate.h"
#include "TTerrainInterface.h"
#include "TNewDelete.h"

ATerritoryDecalUpdate::ATerritoryDecalUpdate()
    : m_fAlphaRate(0.0f), m_fAlpha(0.0f), m_fDuration(0.0f), m_unk1C(0.0f), m_pTerritory(0)
{
}

void ATerritoryDecalUpdate::SetUpdateOn(AUnitTerritory& territory, float duration)
{
    m_pTerritory = &territory;
    m_unk1C = 1.0f;
    m_fDuration = duration;
    if (territory.m_oDecals.Count() > 0)
    {
        m_fAlpha = territory.m_oDecals.Begin()->m_pDecal->GetAlpha();
        m_fAlphaRate = -m_cfBlendAmount;
    }
    else
    {
        m_fAlphaRate = 0.05f;
        m_fAlpha = 0.0f;
        CreateDecals();
    }
}

void ATerritoryDecalUpdate::UpdateDecals()
{
    Toshi::TNodeList<ATerritoryDecal>& decals = m_pTerritory->m_oDecals;
    for (Toshi::TNodeList<ATerritoryDecal>::Iterator it = decals.Begin(); it != decals.End(); ++it)
    {
        it->m_pDecal->SetAlpha(m_fAlpha);
    }
}

void ATerritoryDecalUpdate::RemoveDecals()
{
    if (m_pTerritory)
    {
        m_pTerritory->m_oDecals.DeleteAll();
    }
}
