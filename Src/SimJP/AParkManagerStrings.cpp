// AParkManager: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AParkManager.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitBuilding.h"
#include "AUnitManager.h"
#include "TSystem.h"
#include "ALocale.h"
#include "PPropertyValue.h"

extern AApplication g_oTheApp;

bool AParkManager::GetToggleParkOpenClosedInfo(Toshi::TLString& title, Toshi::TLString& message, Toshi::TLString& action)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    ParkState nextState = GetToggleParkOpenClosedState();
    Toshi::TLString description = GetParkStateDescriptionLabel(m_eParkState);
    if (m_eParkState == 4)
    {
        action = locale->Get(0x202E);
    }
    else
    {
        action = GetParkStateActionLabel(nextState);
    }
    title = ALocale::FormatTags(0x2036, PPropertyValue(action));
    message = ALocale::FormatTags(0x2035, PPropertyValue(description), PPropertyValue(action));
    return true;
}

bool AParkManager::GetToggleParkEmergencyInfo(Toshi::TLString& heading, Toshi::TLString& message, Toshi::TLString& hint)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    bool changed;
    int headingText;
    int messageText;
    if (GetToggleParkEmergencyState() != m_eParkState)
    {
        changed = true;
        if (m_eParkState == 4)
        {
            hint = locale->Get(0x202E);
        }
        else
        {
            hint = locale->Get(0x202D);
        }
        headingText = 0x2036;
        messageText = 0x2035;
    }
    else
    {
        changed = false;
        hint = locale->Get(0x202D);
        headingText = 0x2038;
        messageText = 0x2037;
    }
    Toshi::TLString stateLabel = GetParkStateDescriptionLabel(m_eParkState);
    heading = ALocale::FormatTags(headingText, PPropertyValue(hint));
    message = ALocale::FormatTags(messageText, PPropertyValue(stateLabel), PPropertyValue(hint));
    return changed;
}

void AParkManager::CreateInitialStructures()
{
    g_oTheApp.GetRootTask()->GetGameController()->GetParkManager();
    CreateBuilding("Kiosk", 0x127, 0, 0x203, Toshi::TVector3::VEC_POSX);
    CreateBuilding("Toilet", 0x127, 0, 0x235, Toshi::TVector3::VEC_POSX);
    CreateBuilding("MaintDep", 0x15E, 0, 0x1F4, Toshi::TVector3::VEC_POSX);
}

AUnitBuilding* AParkManager::GetJpiBuilding() const
{
    static Toshi::TPCString s_oTypeName = Toshi::TSystem::GetCStringPool()->Get("Jpi");
    AUnit* building = 0;
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && it->GetTypeInfo()->m_oTypeName == s_oTypeName)
        {
            building = it.Get();
            break;
        }
    }
    return building ? static_cast<AUnitBuilding*>(building) : 0;
}
