// AAutosaveManager
#include "ARegisteredClasses.h"

AAutosaveManager* __stdcall AAutosaveManager::GetInstance()
{
    return ms_pInstance;
}
