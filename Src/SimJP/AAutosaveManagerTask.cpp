// AAutosaveManager (SimJP.exe): the autosave task's constructor, destructor and task callbacks. The options code is in
// AAutosaveManager.cpp, so that OnCreate calls DeserialiseOptions out of line, as the original does.
#include "ARegisteredClasses.h"
#include "AOptions.h"


AAutosaveManager::AAutosaveManager()
{
    m_bActive = false;
    m_fUnk28 = 0.0f;
    m_fAutosaveFrequency = 0.0f;
    m_fUnk30 = 0.0f;
    m_iAutosaveFiles = 2;
    m_iUnk38 = 0;
    s_pInstance = this;
}

void AAutosaveManager::OnDeactivate()
{
    TTask::OnDeactivate();
    m_bActive = false;
}

void AAutosaveManager::OnActivate()
{
    TTask::OnActivate();
    m_bActive = true;
    m_fUnk28 = 0.0f;
    m_fUnk30 = 0.0f;
}

bool AAutosaveManager::OnCreate()
{
    AAutosaveManager* manager = s_pInstance;
    manager->DeserialiseOptions(*AOptions::GetOptions());
    return TTask::OnCreate();
}

AAutosaveManager::~AAutosaveManager()
{
    s_pInstance = 0;
}
