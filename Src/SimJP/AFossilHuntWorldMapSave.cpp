// AFossilHuntWorldMap (SimJP.exe): saving.
#include "AFossilHuntWorldMap.h"
#include "AGUISystem.h"

bool AFossilHuntWorldMap::Serialise(PProperties* properties)
{
    if (!AFossilHuntRegionMap::Serialise(properties))
    {
        return false;
    }
    return true;
}

bool AFossilHuntWorldMap::OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (GetSelectedRegion())
    {
        SetFixedSelectedRegion(true);
        AGUISystem::GetGUISystem()->GetInputContext()->PopupContextMenu(this);
        return true;
    }
    return false;
}
