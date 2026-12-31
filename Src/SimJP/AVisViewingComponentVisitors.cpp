// AVisViewingComponent: the visitors that watch.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisViewingComponent.h"

AVisViewingComponent::AVisViewingComponent()
    : m_fPerceptionRange(100.0f), m_fDuration(0.5f)
{
    m_iNumUsers = 0;
    m_aoUsers = new Toshi::TManagedPtr<AUnitProxy>[32];
    for (int i = 0; i < 32; i++)
    {
        m_aoUsers[i] = 0;
    }
}

AVisViewingComponent::~AVisViewingComponent()
{
    delete[] m_aoUsers;
}

int AVisViewingComponent::GetPathCodeForName(const Toshi::TPCString& name)
{
    int path = -1;
    if (name->CompareNoCase("StartViewing", -1) == 0)
    {
        path = 0;
    }
    else if (name->CompareNoCase("EndViewing", -1) == 0)
    {
        path = 1;
    }
    else if (name->CompareNoCase("WaitViewing", -1) == 0)
    {
        path = 2;
    }
    else if (name->CompareNoCase("StartWaitViewing", -1) == 0)
    {
        path = 3;
    }
    return path;
}

void AVisViewingComponent::UnitExitedPath(AUnit& unit, int path)
{
    if (!(unit.GetUnitFlags() & AUnit::UNITFLAG_DYING) && (unit.GetUnitFlags() & AUnit::UNITFLAG_VISITOR))
    {
        if (path == 0 || path == 3)
        {
            ChargeFee(static_cast<AVisitorInterface&>(unit));
            AddUserToList(unit);
        }
        else if (path == 1)
        {
            AddVisitorDirtiness();
            RemoveUserFromList(unit);
            static_cast<AVisitorInterface&>(unit).VisitorAcceptsBuildingAttraction(*this, g_8c4b3c);
            static_cast<AVisitorInterface&>(unit).VisitorVisitedDinoAttractionBuilding(*this);
        }
    }
}

float AVisViewingComponent::GetPathExitDelay(const AUnit& unit, int path)
{
    if (path == 2 || path == 3)
    {
        const AVisData* data = GetVisData();
        return data->GetBaseDuration() + m_fDuration * data->GetRangeDuration();
    }
    return 0.0f;
}

AUnitComponent::AUserAestheticState AVisViewingComponent::GetUserAestheticState(AUnit& unit, int path)
{
    if (!m_oEnclosureAnalyser.DetectedAnyDinosaurs())
    {
        return static_cast<AUserAestheticState>(2);
    }
    float quality = m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(1));
    quality += m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(0));
    quality += m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(static_cast<AQualities::QualityTypes>(2));
    return quality >= 0.25f ? static_cast<AUserAestheticState>(1) : static_cast<AUserAestheticState>(0);
}

float AVisViewingComponent::GetServiceQuality() const
{
    float quality = 0.0f;
    for (int i = 0; i < AQualities::NUM_QUALITIES; i++)
    {
        quality += m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(i);
    }
    quality = quality / 3.0f;
    quality = quality * 0.2f + m_fDuration * -0.2f;
    const AVisData* data = GetVisData();
    return data->GetBaseQuality() + data->GetRangeQuality() * quality;
}

float AVisViewingComponent::GetDinoQuality(AQualities::QualityTypes type) const
{
    return m_oEnclosureAnalyser.GetCurrentQualities().GetValueCapped(type);
}

void AVisViewingComponent::Imp_UpdateControl(float deltaTime)
{
    AVisComponent::Imp_UpdateControl(deltaTime);
    m_oEnclosureAnalyser.OnUpdate(deltaTime);
    for (int i = 0; i < m_iNumUsers; i++)
    {
        if (m_aoUsers[i] == 0 || m_aoUsers[i]->GetUnit() == 0)
        {
            continue;
        }
        m_oEnclosureAnalyser.UpdateVisitorExperience(static_cast<AVisitorInterface&>(*m_aoUsers[i]->GetUnit()), deltaTime);
    }
}

int AVisViewingComponent::FindUserInList(const AUnit& unit) const
{
    for (int i = 0; i < m_iNumUsers; i++)
    {
        if (m_aoUsers[i] != 0 && m_aoUsers[i]->GetUnit() != 0 && &unit == m_aoUsers[i]->GetUnit())
        {
            return i;
        }
    }
    return -1;
}

void AVisViewingComponent::AddUserToList(AUnit& unit)
{
    m_aoUsers[m_iNumUsers] = unit.m_oProxy;
    m_iNumUsers++;
}

// The last user takes the free place
void AVisViewingComponent::RemoveUserFromList(int index)
{
    if (m_iNumUsers > 1)
    {
        m_aoUsers[index] = m_aoUsers[m_iNumUsers - 1];
        m_aoUsers[m_iNumUsers - 1] = 0;
    }
    else
    {
        m_aoUsers[0] = 0;
    }
    m_iNumUsers--;
}
