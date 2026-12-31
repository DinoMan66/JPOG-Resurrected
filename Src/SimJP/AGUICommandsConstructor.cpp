// AGUICommands: construction and destruction. Apart from the functions that fill the tables, which are called out of line.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGUICommands.h"
#include "TNewDelete.h"

AGUICommands::AGUICommands()
    : m_oCommands(111)
{
    ms_pSingleton = this;
    Toshi::TSystem::GetLocale();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_piTextIDs = new int[NUM_COMMANDS];
    MapContextButtons(pool);
    MapDirectInput(pool);
    MapRangerHelicopterModes(pool);
    MapOrders(pool);
    MapFossilHunt(pool);
    MapHeadOffice(pool);
    MapConstruction(pool);
    m_piTextIDs[0x94] = 0x28B0;
    m_aoNames[0x94] = pool->Get("CameraZoomRotate");
    m_oCommands.Set(m_aoNames[0x94], static_cast<eSimJPCommandEnum>(0x94));
    m_piTextIDs[0x95] = 0x28B1;
    m_aoNames[0x95] = pool->Get("CameraTranslate");
    m_oCommands.Set(m_aoNames[0x95], static_cast<eSimJPCommandEnum>(0x95));
}

AGUICommands::~AGUICommands()
{
    ms_pSingleton = 0;
    delete[] m_piTextIDs;
}
