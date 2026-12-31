// AUnitSelection: the names over the units.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitSelection.h"
#include "AApplication.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AFloatHudElement.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "ASteer.h"
#include "AUnitManager.h"

extern AApplication g_oTheApp;

// Dinosaurs and visitors that are alive get their name, the selected one in its own colour
void AUnitSelection::GenerateCallouts()
{
    if (m_bCalloutsEnabled == true)
    {
        g_oTheApp.GetRootTask();
        ACameraManager::GetCameraManager()->GetActiveCamera()->GetPosition();
        Toshi::TVector3 facing;
        ACameraManager::GetCameraManager()->GetActiveCamera()->GetFacing(facing);
        Toshi::TGUIColour colour = GetSelectionColour(static_cast<UnitSelectionColour>(0));
        AUnit* selectedUnit = GetSelectedUnit();
        AFloatHudElement* floatHudElement = AParkManager::GetParkManager()->GetFloatHudElement();
        m_apActiveCallouts.SetCount(0);
        m_iNumActiveCallouts = 0;
        Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
        for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != units.End(); ++it)
        {
            unsigned int flags = it->GetUnitFlags();
            if (!(flags & AUnit::UNITFLAG_DYING) && (flags & AUnit::UNITFLAG_AESTHETICS)
                && ((flags & AUnit::UNITFLAG_DINOSAUR) || (flags & AUnit::UNITFLAG_VISITOR)))
            {
                floatHudElement->AddFloat(it->GetScreenName(), it.Get() == selectedUnit ? m_oSelectionColour : colour, it->GetSteer().GetPosition());
            }
        }
    }
}
