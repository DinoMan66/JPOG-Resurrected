// AComponentClasses: class registration functions of the unit and building components.
#include "AComponentClasses.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

void __stdcall AAuxAestheticComponent::DeinitialiseStatic()
{
}

void __stdcall AAuxAestheticComponent::InitialiseStatic()
{
}

TClass& AAuxAestheticComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall AHelipadEntranceComponent::DeinitialiseStatic()
{
}

void __stdcall AHelipadEntranceComponent::InitialiseStatic()
{
}

TClass& AHelipadEntranceComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall ATerrainAnalyserComponent::DeinitialiseStatic()
{
}

void __stdcall ATerrainAnalyserComponent::InitialiseStatic()
{
}

TClass& ATerrainAnalyserComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall ATreeAnalyserComponent::DeinitialiseStatic()
{
}

void __stdcall ATreeAnalyserComponent::InitialiseStatic()
{
}

TClass& ATreeAnalyserComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall AVisRestComponent::DeinitialiseStatic()
{
}

void __stdcall AVisRestComponent::InitialiseStatic()
{
}

TClass& AVisRestComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall AVisWasteComponent::DeinitialiseStatic()
{
}

void __stdcall AVisWasteComponent::InitialiseStatic()
{
}

TClass& AVisWasteComponent::GetClass() const
{
    return m_sClass;
}

void __stdcall AWildLifeAnalyserComponent::DeinitialiseStatic()
{
}

void __stdcall AWildLifeAnalyserComponent::InitialiseStatic()
{
}

TClass& AWildLifeAnalyserComponent::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall AAuxAestheticComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) AAuxAestheticComponent;
}

Toshi::TObject* __stdcall AAuxAestheticComponent::CreateObject()
{
    return new AAuxAestheticComponent;
}

Toshi::TObject* __stdcall AHelipadEntranceComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) AHelipadEntranceComponent;
}

Toshi::TObject* __stdcall AHelipadEntranceComponent::CreateObject()
{
    return new AHelipadEntranceComponent;
}

Toshi::TObject* __stdcall AVisRestComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) AVisRestComponent;
}

Toshi::TObject* __stdcall AVisRestComponent::CreateObject()
{
    return new AVisRestComponent;
}

Toshi::TObject* __stdcall AVisWasteComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) AVisWasteComponent;
}

Toshi::TObject* __stdcall AVisWasteComponent::CreateObject()
{
    return new AVisWasteComponent;
}

Toshi::TObject* __stdcall ATerrainAnalyserComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) ATerrainAnalyserComponent;
}

Toshi::TObject* __stdcall ATerrainAnalyserComponent::CreateObject()
{
    return new ATerrainAnalyserComponent;
}

Toshi::TObject* __stdcall ATreeAnalyserComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) ATreeAnalyserComponent;
}

Toshi::TObject* __stdcall ATreeAnalyserComponent::CreateObject()
{
    return new ATreeAnalyserComponent;
}

Toshi::TObject* __stdcall AWildLifeAnalyserComponent::CreateObjectInPlace(void* memory)
{
    return new (memory) AWildLifeAnalyserComponent;
}

Toshi::TObject* __stdcall AWildLifeAnalyserComponent::CreateObject()
{
    return new AWildLifeAnalyserComponent;
}

float AVisWasteComponent::GetPathExitDelay(const AUnit& unit, int path)
{
    if (path == 2)
        return g_d0c234;
    return g_d0c230;
}

AUnitHelicopter* AHelipadEntranceComponent::GetLastHelicopter()
{
    if (m_oHelicopter && m_oHelicopter->m_pUnit)
        return reinterpret_cast<AUnitHelicopter*>(m_oHelicopter->m_pUnit);
    return NULL;
}

void AHelipadEntranceComponent::StartDeparture()
{
    m_oHelicopter = NULL;
    HaveDeparted();
}

void AAuxAestheticComponent::PlayItem(int index)
{
    PlayItem(&m_aItems[index]);
}

bool AHelipadEntranceComponent::Serialise(ASaveData& data)
{
    AParkEntranceComponent::Serialise(data);
    AUnitManager::ms_pSingleton->SerialiseUnitProxy(data, m_oHelicopter);
    return true;
}

AVisRestComponent::AVisRestComponent()
{
}

AVisRestComponent::~AVisRestComponent()
{
}

AVisWasteComponent::AVisWasteComponent()
{
}

AVisWasteComponent::~AVisWasteComponent()
{
}

AVisitorInterface::VisitorDrive AVisRestComponent::GetPrimaryVisitorDrive() const
{
    return (AVisitorInterface::VisitorDrive)2;
}

AVisitorInterface::VisitorDrive AVisWasteComponent::GetPrimaryVisitorDrive() const
{
    return (AVisitorInterface::VisitorDrive)1;
}

ATerrainAnalyserComponent::ATerrainAnalyserComponent(float range, APhotoAnalyser* analyser) : APhotoAnalyserComponent(range, analyser)
{
}

ATreeAnalyserComponent::ATreeAnalyserComponent(float range, APhotoAnalyser* analyser) : APhotoAnalyserComponent(range, analyser)
{
}

AWildLifeAnalyserComponent::AWildLifeAnalyserComponent(float range, APhotoAnalyser* analyser) : APhotoAnalyserComponent(range, analyser)
{
}
