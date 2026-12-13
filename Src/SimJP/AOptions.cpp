// AOptions: the player's settings.
#include "AOptions.h"
#include "TNewDelete.h"

extern AOptions* g_84b060;

TOSHI_DEFINE_CLASS_FUNCTIONS(AOptions)

int AOptions::GetAutoSaveState() const
{
    return m_iAutoSaveState;
}

void AOptions::SetAutoSaveState(int state)
{
    m_iAutoSaveState = state;
}

PProperties* AOptions::GetCurrentProperties()
{
    return m_pCurrentProperties;
}

Toshi::TEmitter<AOptions, AOptionChangeEvent>* AOptions::GetOptionChangeEmitter()
{
    return &m_oOptionChangeEmitter;
}

Toshi::TEmitter<AOptions, AOptionLoadEvent>* AOptions::GetOptionLoadEmitter()
{
    return &m_oOptionLoadEmitter;
}

AOptions* __stdcall AOptions::GetOptions()
{
    return g_84b060;
}
