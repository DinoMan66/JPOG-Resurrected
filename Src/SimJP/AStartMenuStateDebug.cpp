// AStartMenuState::GenerateDinoDebugList: the three menus with the dinosaurs, for debugging.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStartMenuState.h"
#include "AGUIMenuItem.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

void AStartMenuState::GenerateDinoDebugList(AGUIMenuItem* menu)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString fileName("Data/DinoList.ini");
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AGUIMenuItem* menus[3];
    menus[0] = menu->AddItem(locale->GetTemporary(L"Dinos 1"), static_cast<AGUIMenuItem::ItemType>(2), 5);
    menus[1] = menu->AddItem(locale->GetTemporary(L"Dinos 2"), static_cast<AGUIMenuItem::ItemType>(2), 5);
    menus[2] = menu->AddItem(locale->GetTemporary(L"Dinos 3"), static_cast<AGUIMenuItem::ItemType>(2), 5);
    int menuIndex = 0;
    PPropertyReader reader;
    PProperties properties;
    if (!reader.Load(fileName, properties))
    {
        return;
    }
    const PPropertyValue* value = properties.GetProperty(pool->Get("DinoList"));
    const PPropertyValueArray* names;
    if (!value || !(names = value->GetArray()) || !names->CanBeTypeArray(PPropertyValue::TYPE_TPCSTRING, -1))
    {
        return;
    }
    int count = names->Count();
    for (int i = 0; i < count; i++)
    {
        Toshi::TPCString name((*names)[i].GetTPCString());
        Toshi::TLString hints[2];
        Toshi::TLString label = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(name.GetCString().GetString(0)));
        menus[menuIndex]->PGUIMenuTreeItem::AddItem(new AGUIMenuItem(menus[menuIndex]->GetStyle(), name, hints, PPropertyValue(label),
                                                                     PPropertyValue(), static_cast<AGUIMenuItem::ItemType>(3), 5));
        // Twelve names fit in a menu
        if (i % 12 == 11)
        {
            menuIndex++;
        }
    }
}
