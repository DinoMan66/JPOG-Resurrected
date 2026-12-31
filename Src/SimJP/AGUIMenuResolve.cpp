// AGUIMenu::ResolveUnits (a menu item for a unit gets the name of the unit type as its label) and RefreshHints.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TLString.h"
#include "TNewDelete.h"

void AGUIMenu::ResolveUnits(AGUIMenuItem* item)
{
    AUnitFactory* factory = AUnitManager::GetUnitManager()->GetUnitFactory();
    PGUIItemData* end = item->GetChildren().End();
    for (Toshi::TNodeList<PGUIItemData>::Iterator it = item->GetChildren().Begin(); it != end; ++it)
    {
        AGUIMenuItem* child = static_cast<AGUIMenuItem*>(it.Get());
        if (child->GetType() == 3 && child->GetParameterValues()[0].GetTLString()->IsEmpty())
        {
            AUnitFactoryUnitType* type = factory->GetUnitType(child->GetCommand());
            Toshi::TLString label;
            if (type)
            {
                label = type->GetScreenName();
            }
            child->SetState(child->GetState() | 5);
            child->GetParameterValues()[0] = label;
        }
        ResolveUnits(child);
    }
}

// Every item below the given one shows the hints of the given kind
void AGUIMenu::RefreshHints(AGUIMenuItem* item, AGUIMenuItem::HintTypes type)
{
    PGUIItemData* end = item->GetChildren().End();
    for (Toshi::TNodeList<PGUIItemData>::Iterator it = item->GetChildren().Begin(); it != end; ++it)
    {
        AGUIMenuItem* child = static_cast<AGUIMenuItem*>(it.Get());
        child->SetHintType(type);
        RefreshHints(child, type);
    }
}
