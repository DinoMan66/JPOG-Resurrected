// AEnclosureAnalyser: how a dinosaur judges its enclosure.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AEnclosureAnalyser.h"
#include "PPropertyValue.h"
#include "ALocale.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AEnclosureAnalyser)

bool AEnclosureAnalyser::Create()
{
    return false;
}




int AEnclosureAnalyser::GetClassIndividualCountSingle(int dinoClass)
{
    return m_aucClassCounts[dinoClass];
}

AUnit& AEnclosureAnalyser::GetOwner() const
{
    return *m_oOwnerProxy.Get()->m_pUnit;
}

void AEnclosureAnalyser::SetFlag(AEnclosureAnalyser::Flags flag, bool enable)
{
    if (enable)
    {
        m_ucFlags |= flag;
    }
    else
    {
        m_ucFlags &= ~flag;
    }
}


float AEnclosureAnalyser::GetVisibility(const AUnitManager::AUnitActionEvent& event) const
{
    return 1.0f;
}


void AEnclosureAnalyser::GetClassIndividualCount(int* const counts)
{
    counts[0] = m_aucClassCounts[0];
    counts[1] = m_aucClassCounts[1];
    counts[2] = m_aucClassCounts[2];
    counts[3] = m_aucClassCounts[3];
}

void AHQualities::SetSpecialisedQuality(int quality)
{
    if (quality < 0 || quality >= 3)
        m_iSpecialisedQuality = -1;
    else
        m_iSpecialisedQuality = quality;
}

int AEnclosureAnalyser::GetTotalNumDinosaursDetected()
{
    return m_aucClassCounts[0] + m_aucClassCounts[1] + m_aucClassCounts[2] + m_aucClassCounts[3];
}

void AEnclosureAnalyser::SetPerceptionDirection(const Toshi::TVector3& direction)
{
    m_oPerceptionDirection = direction;
    m_ucFlags |= 4;
}

bool AEnclosureAnalyser::DetectedAnyDinosaurs()
{
    return m_oQualities.GetDinoSeenMask() != 0;
}

Toshi::TLString AEnclosureAnalyser::GetLastDinosaurEvent()
{
    if (m_iNumEventTexts > 0)
    {
        PPropertyValue parameters[3];
        int count = m_iNumEventTexts - 1;
        for (int i = 0; i < count; i++)
        {
            parameters[i].SetTLString(m_aEventTags[i + 1]);
        }
        m_oLastEventText = ALocale::FormatTags(m_aEventTags[0], count, parameters);
        m_iNumEventTexts = 0;
    }
    return m_oLastEventText;
}

void AEnclosureAnalyser::SetOwner(AUnit* owner)
{
    m_oOwnerProxy = owner->m_oProxy;
}

// Only when the enclosure looks in one direction: the point has to be in front
bool AEnclosureAnalyser::IsValidDirection(const Toshi::TVector3& direction) const
{
    if (m_ucFlags & 4)
    {
        return Toshi::TVector3::DotProduct(direction, m_oPerceptionDirection) > 0.0f;
    }
    return true;
}
