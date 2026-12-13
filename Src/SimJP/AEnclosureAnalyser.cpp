// AEnclosureAnalyser: how a dinosaur judges its enclosure.
#include "AEnclosureAnalyser.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AEnclosureAnalyser)

bool AEnclosureAnalyser::Create()
{
    return false;
}

const unsigned int AEnclosureAnalyser::GetPerceivedDinosaurs() const
{
    return m_oQualities.GetDinoSeenMask();
}

const AHQualities& AEnclosureAnalyser::GetCurrentQualities() const
{
    return m_oQualities;
}

float AEnclosureAnalyser::GetPerceptionRadius()
{
    return m_fPerceptionRadius;
}

void AEnclosureAnalyser::SetPerceptionRadius(float radius)
{
    m_fPerceptionRadius = radius;
}

int AEnclosureAnalyser::GetClassIndividualCountSingle(int dinoClass)
{
    return m_aucClassCounts[dinoClass];
}

AUnit& AEnclosureAnalyser::GetOwner() const
{
    return *m_pOwnerProxy->m_pUnit;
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

bool AEnclosureAnalyser::GetFlag(AEnclosureAnalyser::Flags flag) const
{
    return (m_ucFlags & flag) != 0;
}

float AEnclosureAnalyser::GetVisibility(const AUnitManager::AUnitActionEvent& event) const
{
    return 1.0f;
}

void AEnclosureAnalyser::SetOnlyDetectActiveDinos(bool enable)
{
    SetFlag(FLAG_ONLY_DETECT_ACTIVE_DINOS, enable);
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
