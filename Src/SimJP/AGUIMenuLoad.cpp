// AGUIMenu::Load: reads the menus of a file.
// the string functions are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AGUISystem.h"
#include "AGUIMenuItem.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "TGUIInterface.h"
#include "TGUIWidget.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

// The names of the properties of a menu, shared with LoadMenu
extern Toshi::TPCString g_852900;           // "menu"
extern Toshi::TPCString g_852904;           // "submenu"
extern Toshi::TPCString g_852908;           // "command"
extern Toshi::TPCString g_85290c;           // "dialog"
extern Toshi::TPCString g_852910;           // "unit"
extern Toshi::TPCString g_852914;           // "label"

// A menu that exists already (the same title) gets the new items as well.
bool AGUIMenu::Load(const char* file, PGUIMenuTreeItemStyle* style, PGUIMenuTreeItemStyle* noIconStyle)
{
    PPropertyReader reader;
    PProperties properties;
    if (!reader.Load(file, properties))
    {
        return false;
    }
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    g_852900 = pool->Get("menu");
    g_852904 = pool->Get("submenu");
    g_852908 = pool->Get("command");
    g_85290c = pool->Get("dialog");
    g_852910 = pool->Get("unit");
    g_852914 = pool->Get("label");
    for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties.Begin(); it != properties.End(); ++it)
    {
        const PPropertyName& name = it->GetName();
        if (name.GetName() == g_852900)
        {
            Toshi::TPCString menuName(name.GetSubName());
            if (!it->GetValue()->IsType(PPropertyValue::TYPE_PROPS))
            {
                return false;
            }
            Toshi::TLString title = locale->Get(Toshi::TCString().Format("Menu_%s", name.GetSubName().GetCString().GetString(0)));
            Toshi::TLString hints[2];
            hints[1] = locale->GetOptional(Toshi::TCString().Format("Menu_%s_Tip_SiteB", name.GetSubName().GetCString().GetString(0)));
            hints[0] = locale->GetOptional(Toshi::TCString().Format("Menu_%s_Tip", name.GetSubName().GetCString().GetString(0)));
            if (hints[1] == Toshi::TLString())
            {
                hints[1] = hints[0];
            }
            PGUIMenuTreeItem* item = m_pRootItem->FindChildItem(title, false);
            if (!item)
            {
                item = new AGUIMenuItem(style, name.GetSubName(), hints, PPropertyValue(title), PPropertyValue(), static_cast<AGUIMenuItem::ItemType>(0), 5);
                m_pRootItem->AddItem(item);
            }
            LoadMenu(it->GetValue()->GetProperties(), menuName, item, style, noIconStyle);
        }
    }
    return true;
}

// Every item of a menu has its texts and its picture under the name Menu_<menu>_<item>.
bool AGUIMenu::LoadMenu(PProperties* properties, const Toshi::TPCString& menuName, PGUIMenuTreeItem* item, PGUIMenuTreeItemStyle* style,
                        PGUIMenuTreeItemStyle* noIconStyle)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString command;
    Toshi::TGUIInterface* guiInterface = AGUISystem::GetGUISystem()->GetGUIInterface();
    for (Toshi::TQList<PProperties::PProperty>::Iterator it = properties->Begin(); it != properties->End(); ++it)
    {
        const PPropertyName& name = it->GetName();
        Toshi::TPCString type = name.GetName();
        if (type == g_852904)
        {
            const PPropertyValue* value = it->GetValue();
            if (!value->IsType(PPropertyValue::TYPE_PROPS))
            {
                return false;
            }
            Toshi::TGUITextureSection* texture = guiInterface->FindTextureSection(pool->Get(
                Toshi::TCString().Format("Menu_%s_%s", menuName->GetString(0), name.GetSubName()->GetString(0))));
            Toshi::TLString title =
                locale->Get(Toshi::TCString().Format("Menu_%s_%s", menuName->GetString(0), name.GetSubName()->GetString(0)));
            Toshi::TLString hints[2];
            hints[1] = locale->GetOptional(
                Toshi::TCString().Format("Menu_%s_%s_Tip_SiteB", menuName->GetString(0), name.GetSubName()->GetString(0)));
            hints[0] = locale->GetOptional(Toshi::TCString().Format("Menu_%s_%s_Tip", menuName->GetString(0), name.GetSubName()->GetString(0)));
            if (hints[1] == Toshi::TLString())
            {
                hints[1] = hints[0];
            }
            PGUIMenuTreeItemStyle* itemStyle = texture ? style : noIconStyle;
            command.Format("%s_%s", menuName->GetString(0), name.GetSubName()->GetString(0));
            PGUIMenuTreeItem* child = item->FindChildItem(title, false);
            if (!child)
            {
                child = new AGUIMenuItem(itemStyle, pool->Get(command), hints, PPropertyValue(title), PPropertyValue(texture),
                                           static_cast<AGUIMenuItem::ItemType>(0), 5);
                item->AddItem(child);
            }
            LoadMenu(value->GetProperties(), menuName, child, style, noIconStyle);
        }
        else if (type == g_852908)
        {
            const PPropertyValue* value = it->GetValue();
            if (!value->IsType(PPropertyValue::TYPE_TPCSTRING))
            {
                return false;
            }
            Toshi::TGUITextureSection* texture = guiInterface->FindTextureSection(pool->Get(
                Toshi::TCString().Format("Menu_%s_%s", menuName->GetString(0), value->GetTPCString()->GetString(0))));
            Toshi::TLString title =
                locale->Get(Toshi::TCString().Format("Menu_%s_%s", menuName->GetString(0), value->GetTPCString()->GetString(0)));
            Toshi::TLString hints[2];
            hints[1] = locale->GetOptional(
                Toshi::TCString().Format("Menu_%s_%s_Tip_SiteB", menuName->GetString(0), value->GetTPCString()->GetString(0)));
            hints[0] = locale->GetOptional(Toshi::TCString().Format("Menu_%s_%s_Tip", menuName->GetString(0), value->GetTPCString()->GetString(0)));
            if (hints[1] == Toshi::TLString())
            {
                hints[1] = hints[0];
            }
            PGUIMenuTreeItemStyle* itemStyle = texture ? style : noIconStyle;
            item->AddItem(new AGUIMenuItem(itemStyle, value->GetTPCString(), hints, PPropertyValue(title), PPropertyValue(texture),
                                           static_cast<AGUIMenuItem::ItemType>(2), 5));
        }
        else if (type == g_85290c)
        {
            const PPropertyValue* value = it->GetValue();
            if (!value->IsType(PPropertyValue::TYPE_TPCSTRING))
            {
                return false;
            }
            // the item has the heading of its dialog
            Toshi::TGUIWidget* widget = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTopLevelInstance(value->GetTPCString(), 0);
            if (!widget)
            {
                return false;
            }
            widget = widget->FindNamedChild("Heading");
            if (!widget)
            {
                return false;
            }
            Toshi::TGUITextureSection* texture = guiInterface->FindTextureSection(pool->Get(
                Toshi::TCString().Format("Menu_%s_%s", menuName->GetString(0), value->GetTPCString()->GetString(0))));
            Toshi::TLString title = widget->GetParameter(0).GetTLString();
            Toshi::TLString hints[2];
            hints[1] = locale->GetOptional(
                Toshi::TCString().Format("Menu_%s_%s_Tip_SiteB", menuName->GetString(0), value->GetTPCString()->GetString(0)));
            hints[0] = locale->GetOptional(Toshi::TCString().Format("Menu_%s_%s_Tip", menuName->GetString(0), value->GetTPCString()->GetString(0)));
            if (hints[1] == Toshi::TLString())
            {
                hints[1] = hints[0];
            }
            PGUIMenuTreeItemStyle* itemStyle = texture ? style : noIconStyle;
            item->AddItem(new AGUIMenuItem(itemStyle, value->GetTPCString(), hints, PPropertyValue(title), PPropertyValue(texture),
                                           static_cast<AGUIMenuItem::ItemType>(1), 5));
        }
        else if (type == g_852910)
        {
            const PPropertyValue* value = it->GetValue();
            if (!value->IsType(PPropertyValue::TYPE_TPCSTRING))
            {
                return false;
            }
            Toshi::TGUITextureSection* texture = guiInterface->FindTextureSection(pool->Get(
                Toshi::TCString().Format("Menu_%s_%s", menuName->GetString(0), value->GetTPCString()->GetString(0))));
            Toshi::TLString hints[2];
            hints[1] = locale->GetOptional(
                Toshi::TCString().Format("Menu_%s_%s_Tip_SiteB", menuName->GetString(0), value->GetTPCString()->GetString(0)));
            hints[0] = locale->GetOptional(Toshi::TCString().Format("Menu_%s_%s_Tip", menuName->GetString(0), value->GetTPCString()->GetString(0)));
            if (hints[1] == Toshi::TLString())
            {
                hints[1] = hints[0];
            }
            unsigned int enabled = 0;
            Toshi::TLString title;
            AUnitManager* unitManager = AUnitManager::GetUnitManager();
            if (unitManager)
            {
                AUnitFactoryUnitType* unitType = unitManager->GetUnitType(value->GetTPCString());
                if (unitType)
                {
                    title = unitType->GetScreenName();
                    enabled = AGUIMenuItem::STATE_ENABLED;
                }
            }
            PGUIMenuTreeItemStyle* itemStyle = texture ? style : noIconStyle;
            item->AddItem(new AGUIMenuItem(itemStyle, value->GetTPCString(), hints, PPropertyValue(title), PPropertyValue(texture),
                                           static_cast<AGUIMenuItem::ItemType>(3), enabled | 4));
        }
        else if (type == g_852914)
        {
            const PPropertyValue* value = it->GetValue();
            if (!value->IsType(PPropertyValue::TYPE_TPCSTRING))
            {
                return false;
            }
            Toshi::TGUITextureSection* texture = guiInterface->FindTextureSection(pool->Get(
                Toshi::TCString().Format("Menu_%s_%s", menuName->GetString(0), name.GetSubName()->GetString(0))));
            Toshi::TLString title = locale->GetTemporary(Toshi::TWString(value->GetTPCString()->GetString(0)));
            PGUIMenuTreeItemStyle* itemStyle = texture ? style : noIconStyle;
            item->AddItem(new AGUIMenuItem(itemStyle, Toshi::TPCString(), Toshi::TLString(), PPropertyValue(title), PPropertyValue(texture),
                                           static_cast<AGUIMenuItem::ItemType>(4), 4));
        }
        else
        {
            return false;
        }
    }
    return true;
}
