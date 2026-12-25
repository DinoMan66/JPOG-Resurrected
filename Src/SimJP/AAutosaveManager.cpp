// AAutosaveManager (SimJP.exe): the instance and the options. The task itself is in AAutosaveManagerTask.cpp.
#include "ARegisteredClasses.h"
#include "AOptions.h"

AAutosaveManager* __stdcall AAutosaveManager::GetInstance()
{
    return s_pInstance;
}

bool AAutosaveManager::DeserialiseOptions(AOptions& options)
{
    options.GetOption("AutosaveFrequency", m_fAutosaveFrequency);
    options.GetOption("AutosaveFiles", m_iAutosaveFiles);
    return true;
}

bool AAutosaveManager::SerialiseOptions(AOptions& options)
{
    options.PutOption("AutosaveFrequency", m_fAutosaveFrequency);
    options.PutOption("AutosaveFiles", m_iAutosaveFiles);
    return true;
}
