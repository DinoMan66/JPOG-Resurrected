// AVisibleUnit: base class of the units that have an animated model and components.
#include "AActiveUnit.h"
#include "AAnimatableObject.h"

AAccessorTable* __stdcall AVisibleUnit::StaticGetAccessorTable()
{
    return &ms_oVisibleAccessorTable;
}

float AVisibleUnit::GetAutoRunSpeedModifier()
{
    return 1.0f;
}

float AVisibleUnit::GetAutoWalkSpeedModifier()
{
    return 1.0f;
}

void AVisibleUnit::SetAnimBreakpoints()
{
}

unsigned char AVisibleUnit::GetCurrentDrive() const
{
    return 0;
}

bool AVisibleUnit::IsHashException() const
{
    if (m_eHashException == 0)
    {
        return false;
    }
    return true;
}

bool AVisibleUnit::IsHashExclude() const
{
    if ((GetUnitFlags() & 0x10) != 0)
    {
        return true;
    }
    return false;
}

AUnitNNPerception* AVisibleUnit::GetNNPerception() const
{
    return m_pNNPerception;
}

bool AVisibleUnit::HashTimeStampCheck(unsigned int timeStamp)
{
    if (timeStamp != m_uiHashTimeStamp)
    {
        m_uiHashTimeStamp = timeStamp;
        return true;
    }
    return false;
}

AUnitHashRef* AVisibleUnit::GetUnitHashRef() const
{
    return m_pUnitHashRef;
}

const unsigned int AVisibleUnit::GetHashTimeStamp() const
{
    return m_uiHashTimeStamp;
}

void AVisibleUnit::SetHashTimeStamp(unsigned int timeStamp)
{
    m_uiHashTimeStamp = timeStamp;
}

void AVisibleUnit::SetUnitHashRef(AUnitHashRef* unitHashRef)
{
    m_pUnitHashRef = unitHashRef;
}

int AVisibleUnit::GetNumTraits() const
{
    return 0x13;
}

AAnimatableObject* AVisibleUnit::GetAnimatableObject() const
{
    return m_pAnimatableObject;
}

void AVisibleUnit::GetSceneGraphType(bool& isAnimated, int& type)
{
    isAnimated = false;
    type = 0;
}

void AVisibleUnit::OnRenderChange(bool enabled)
{
}

bool AVisibleUnit::DoesSatisfyAnyDrives(unsigned char drive) const
{
    return m_usSatisfiedDrives != 0;
}

bool AVisibleUnit::DoesSatisfyDrive(unsigned char drive) const
{
    return (m_usSatisfiedDrives & (1 << drive)) != 0;
}

AUnit::AUnitLOD AVisibleUnit::GetSimLOD() const
{
    return m_eSimLOD;
}

void AVisibleUnit::SetAutoSerialiseComponents(bool autoSerialise)
{
    m_bAutoSerialiseComponents = autoSerialise;
}

void AVisibleUnit::RefreshCollisionGeom()
{
    m_bCollisionGeomDirty = true;
}

AUnit::AUnitHashException AVisibleUnit::SetHashException(AUnitHashException exception)
{
    AUnitHashException previous = m_eHashException;
    m_eHashException = exception;
    return previous;
}

const AUnitComponent* AVisibleUnit::GetComponent(int index) const
{
    return m_ppComponents[index];
}

int AVisibleUnit::GetNumComponents() const
{
    return m_iNumComponents;
}

void AVisibleUnit::PlayAnimTargetCallback(const AAnimBreakpoint* breakpoint)
{
}

void AVisibleUnit::RipUnitAttach(const AAnimBreakpoint* breakpoint)
{
}

void AVisibleUnit::SetSize(float size)
{
    m_pAnimatableObject->f6549c0(size);
}

void AVisibleUnit::SetSizeDeltaIncr(float delta, float time)
{
    m_pAnimatableObject->f6526c0(delta, time);
}

void AVisibleUnit::SetSizeDeltaDecr(float delta, float time)
{
    m_pAnimatableObject->f652730(delta, time);
}

void AVisibleUnit::PostDeserialiseLink()
{
    f4c2870();
    f4dc700();
}

void AVisibleUnit::DestroyAnimationModels()
{
    delete m_pAnimatableObject;
    m_pAnimatableObject = 0;
}

void __stdcall AVisibleUnit::InitialiseStatic()
{
}

void __stdcall AVisibleUnit::DeinitialiseStatic()
{
}

Toshi::TObject* __stdcall AVisibleUnit::CreateObject()
{
    return 0;
}

Toshi::TObject* __stdcall AVisibleUnit::CreateObjectInPlace(void* memory)
{
    return 0;
}

AUnitComponent* AVisibleUnit::GetComponent(int index)
{
    return const_cast<AUnitComponent*>(static_cast<const AVisibleUnit*>(this)->GetComponent(index));
}

AUnitComponent* AVisibleUnit::GetComponent(const Toshi::TClass& c)
{
    return const_cast<AUnitComponent*>(static_cast<const AVisibleUnit*>(this)->GetComponent(c));
}

AUnitComponent* AVisibleUnit::GetComponentExactly(const Toshi::TClass& c)
{
    return const_cast<AUnitComponent*>(static_cast<const AVisibleUnit*>(this)->GetComponentExactly(c));
}

void AVisibleUnit::SetToRunMode(SetModeType type, float value)
{
    SetSpeedMode(type, value, true);
}

void AVisibleUnit::SetToWalkMode(SetModeType type, float value)
{
    SetSpeedMode(type, value, false);
}

bool AVisibleUnit::SetHashing(bool enable)
{
    bool wasEnabled = (m_uiUnitFlags & UNITFLAG_HASHING) != 0;
    if (wasEnabled != enable)
    {
        if (enable == true)
            m_uiUnitFlags |= UNITFLAG_HASHING;
        else
            m_uiUnitFlags &= ~UNITFLAG_HASHING;
    }
    return wasEnabled;
}

bool AVisibleUnit::SetControl(bool enable)
{
    bool wasEnabled = (m_uiUnitFlags & UNITFLAG_CONTROL) != 0;
    if (wasEnabled != enable)
    {
        if (enable == true)
            m_uiUnitFlags |= UNITFLAG_CONTROL;
        else
            m_uiUnitFlags &= ~UNITFLAG_CONTROL;
    }
    return wasEnabled;
}

bool AVisibleUnit::SetMovement(bool enable)
{
    bool wasEnabled = (m_uiUnitFlags & UNITFLAG_MOVEMENT) != 0;
    if (wasEnabled != enable)
    {
        if (enable == true)
            m_uiUnitFlags |= UNITFLAG_MOVEMENT;
        else
            m_uiUnitFlags &= ~UNITFLAG_MOVEMENT;
    }
    return wasEnabled;
}

bool AVisibleUnit::SetAesthetics(bool enable)
{
    bool wasEnabled = (m_uiUnitFlags & UNITFLAG_AESTHETICS) != 0;
    if (wasEnabled != enable)
    {
        if (enable == true)
            m_uiUnitFlags |= UNITFLAG_AESTHETICS;
        else
            m_uiUnitFlags &= ~UNITFLAG_AESTHETICS;
    }
    return wasEnabled;
}

AUnitOrders* __stdcall AVisibleUnit::StaticGetOrders()
{
    return AUnit::StaticGetOrders();
}
