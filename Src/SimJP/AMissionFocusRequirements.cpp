// AMission: the "focus" objective asks for one building of each of six kinds.
#include "AParams.h"
#include "AMission.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TSystem.h"

AParam AMission::FocusRequirementsMet(const AParams& params, AParams& result)
{
    bool met = true;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oCarnivoreFeeder = pool->Get("carnfdsp");
    static Toshi::TPCString s_oHerbivoreFeeder = pool->Get("herbfdsp");
    static Toshi::TPCString s_oViewingPlatform = pool->Get("viewplat");
    static Toshi::TPCString s_oVent = pool->Get("vent");
    static Toshi::TPCString s_oKiosk = pool->Get("kiosk");
    static Toshi::TPCString s_oToilet = pool->Get("toilet");
    int carnivoreFeeders = 0;
    int herbivoreFeeders = 0;
    int viewingPlatforms = 0;
    int vents = 0;
    int kiosks = 0;
    int toilets = 0;
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (it->GetUnitFlags() & AUnit::UNITFLAG_BUILDING)
        {
            const Toshi::TPCString& type = it->GetTypeInfo()->GetTypeName();
            if (type == s_oCarnivoreFeeder)
            {
                carnivoreFeeders++;
            }
            else if (type == s_oHerbivoreFeeder)
            {
                herbivoreFeeders++;
            }
            else if (type == s_oViewingPlatform)
            {
                viewingPlatforms++;
            }
            else if (type == s_oVent)
            {
                vents++;
            }
            else if (type == s_oKiosk)
            {
                kiosks++;
            }
            else if (type == s_oToilet)
            {
                toilets++;
            }
        }
    }
    if (carnivoreFeeders == 0 || herbivoreFeeders == 0 || viewingPlatforms == 0 || vents == 0 || kiosks == 0 || toilets == 0)
    {
        met = false;
    }
    return AParam(met);
}
