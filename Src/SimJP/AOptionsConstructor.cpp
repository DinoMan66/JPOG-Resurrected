// AOptions: construction and destruction.
#include "AOptions.h"
#include "PProperties.h"
#include "TNewDelete.h"

AOptions::AOptions()
    : m_oOptionLoadEmitter(this), m_oOptionChangeEmitter(this), m_iAutoSaveState(1)
{
    ms_pSingleton = this;
    m_pProperties = new PProperties;
    m_pCurrentProperties = m_pProperties;
}

AOptions::~AOptions()
{
    delete m_pProperties;
    m_pProperties = 0;
    m_pCurrentProperties = 0;
    ms_pSingleton = 0;
}
