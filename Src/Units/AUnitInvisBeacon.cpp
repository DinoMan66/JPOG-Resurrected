// An invisible unit used as a marker: it has no drives, no level of detail and cannot die.
#include "UnitsClasses.h"
#include "TMath.h"
#include "TCString.h"

AUnitInvisBeacon::AUnitInvisBeacon()
    : m_fLifeTime(0.0f),
      m_eHashException(AUnit::AUnitHashException_1),
      m_pUnitHashRef(0),
      m_uiHashTimeStamp(0),
      m_pNNPerception(0)
{
}

AUnitInvisBeacon::~AUnitInvisBeacon()
{
    delete m_pNNPerception;
    m_pNNPerception = 0;
}

// The beacon lives for the first trait of its type; it gets a perception of its own and its steering object
bool AUnitInvisBeacon::OnCreate()
{
    bool created = AUnit::OnCreate();
    m_fLifeTime = m_pfTraits[0];
    m_pNNPerception = new AUnitNNPerception;
    m_pNNPerception->Create(Toshi::TCString(m_pTypeInfo->GetName()), false);
    InitialLoadSteeringObject(GetSteerClass());
    return created;
}

// The beacon's steering object always runs at level of detail 2, the level GetSimLOD reports
bool AUnitInvisBeacon::InitialLoadSteeringObject(const Toshi::TClass& steerClass)
{
    m_pSteer = static_cast<ASteer*>(steerClass.CreateObject());
    if (!m_pSteer->Create(Toshi::TVector3::VEC_ZERO, *this, 2))
    {
        delete m_pSteer;
        m_pSteer = 0;
        return false;
    }
    return true;
}

void AUnitInvisBeacon::DeleteComponents()
{
}

AUnit::AUnitHashException AUnitInvisBeacon::SetHashException(AUnit::AUnitHashException exception)
{
    AUnit::AUnitHashException previous = m_eHashException;
    m_eHashException = exception;
    return previous;
}

bool AUnitInvisBeacon::DoesSatisfyAnyDrives(unsigned char) const
{
    return false;
}

bool AUnitInvisBeacon::DoesSatisfyDrive(unsigned char) const
{
    return false;
}

unsigned char AUnitInvisBeacon::GetCurrentDrive() const
{
    return 0;
}

AUnit::AUnitLOD AUnitInvisBeacon::GetSimLOD() const
{
    return static_cast<AUnit::AUnitLOD>(2);
}

void AUnitInvisBeacon::SetSimLOD(AUnit::AUnitLOD)
{
}

bool AUnitInvisBeacon::IsSerialiseable()
{
    return false;
}

bool AUnitInvisBeacon::Imp_UpdateMovement(float)
{
    return true;
}

void AUnitInvisBeacon::OnDestroy()
{
    m_unk14 &= ~0x1c0;
    AUnit::OnDestroy();
}

bool AUnitInvisBeacon::IsHashException() const
{
    if (m_eHashException == AUnit::AUnitHashException_0)
        return false;
    return true;
}

bool AUnitInvisBeacon::IsHashExclude() const
{
    if (m_unk14 & 0x10)
        return true;
    return false;
}

AUnitNNPerception* AUnitInvisBeacon::GetNNPerception() const
{
    return m_pNNPerception;
}

AUnitHashRef* AUnitInvisBeacon::GetUnitHashRef() const
{
    return m_pUnitHashRef;
}

const unsigned int AUnitInvisBeacon::GetHashTimeStamp() const
{
    return m_uiHashTimeStamp;
}

void AUnitInvisBeacon::SetHashTimeStamp(unsigned int timeStamp)
{
    m_uiHashTimeStamp = timeStamp;
}

void AUnitInvisBeacon::SetUnitHashRef(AUnitHashRef* hashRef)
{
    m_pUnitHashRef = hashRef;
}

bool AUnitInvisBeacon::IsUnitDead() const
{
    return false;
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitInvisBeacon)

void AUnitInvisBeacon::Imp_UpdateControl(float deltaTime)
{
    if (m_fLifeTime > 0.0f)
    {
        m_fLifeTime = Toshi::TMath::DecrMinf(m_fLifeTime, deltaTime, 0.0f);
        return;
    }
    m_pUnitManager->DestroyUnit(this);
}
