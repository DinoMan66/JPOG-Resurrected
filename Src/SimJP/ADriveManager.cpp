// ADriveManager
#include "AActiveUnit.h"
#include "TNewDelete.h"

void ADriveManager::SetPrimaryDrive(unsigned char drive)
{
    m_ucPrimaryDrive = drive;
}

void ADriveManager::ForceRefresh()
{
    m_fRefreshTime = 3.0f;
}

void __stdcall ADriveManager::DeinitialiseStatic()
{
}

void __stdcall ADriveManager::InitialiseStatic()
{
}

Toshi::TClass& ADriveManager::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall ADriveManager::CreateObjectInPlace(void* memory)
{
    return new (memory) ADriveManager;
}

Toshi::TObject* __stdcall ADriveManager::CreateObject()
{
    return new ADriveManager;
}

unsigned char ADriveManager::GetPrimaryDrive() const
{
    return m_ucPrimaryDrive;
}
