// AFossilHuntWorldMap: twice as wide as a map of a region.
#include "AFossilHuntWorldMap.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundSet.h"
#include "AFossilHuntManager.h"
#include "AParkManager.h"

void AFossilHuntWorldMap::Layout(short, short)
{
    SetSize(0x200, 0x100);
}

AFossilHuntWorldMap* AFossilHuntWorldMap::Clone() const
{
    return new AFossilHuntWorldMap(*this);
}

Toshi::TObject* __stdcall AFossilHuntWorldMap::CreateObject()
{
    return new AFossilHuntWorldMap;
}

AFossilHuntWorldMap::IconType AFossilHuntWorldMap::GetIconTypeForGround(AFossilHuntGround* ground)
{
    if (!ground->IsEnabled())
    {
        return static_cast<IconType>(0);
    }
    if (ground->IsUnlocked())
    {
        return static_cast<IconType>(3);
    }
    bool available = false;
    if (ground->IsLinkedToGroundSet() && AParkManager::GetFossilHuntManager()->FindHuntingGroundSetForGround(ground)->GetStatus() == 2)
    {
        available = true;
    }
    if (available)
    {
        return static_cast<IconType>(1);
    }
    return static_cast<IconType>(2);
}
