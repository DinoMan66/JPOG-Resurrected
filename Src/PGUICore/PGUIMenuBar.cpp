// PGUIMenuBar accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
// the string assignments are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "PGUIMenuBar.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIMenuBar::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIMenuBar::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUIMenuBar::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIMenuBar::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

Toshi::TGUIWidget* PGUIMenuBar::GetSelectedButton()
{
    return m_pSelectedButton;
}

PGUIMenuTreeItem* PGUIMenuBar::GetRootItem() const
{
    return m_pRootItem;
}

PGUIMenuTree* PGUIMenuBar::GetMenuTree() const
{
    return m_pMenuTree;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIMenuBar::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIMenuBar::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

bool PGUIMenuBar::Serialise(PProperties* properties)
{
    if (!PGUIPanel::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIMenuBar::Deserialise(const PProperties* properties)
{
    if (!PGUIPanel::Deserialise(properties)) {
        return false;
    }
    return true;
}

void PGUIMenuBar::SetRootItem(PGUIMenuTreeItem* item)
{
    m_pRootItem = item;
    m_pSelectedItem = 0;
    UpdateMenu();
    SetSelectedButton(0);
}

void PGUIMenuBar::SetSelectedButton(Toshi::TGUIWidget* button)
{
    if (button) {
        UpdateSelection();
    }
}

// The buttons of the bar are the children of the bar, in the same order as the shown items
PGUIMenuTreeItem* PGUIMenuBar::FindItemData(Toshi::TGUIWidget* widget)
{
    Toshi::TNodeList<PGUIItemData>::Iterator it(m_pRootItem->GetChildren().Begin());
    Toshi::TNodeList<PGUIItemData>::Iterator end(m_pRootItem->GetChildren().End());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator button(GetChildren().Begin());
    for (; it != end; ++it) {
        if (it->GetState() & 4) {
            Toshi::TGUIWidget* current = button.Get();
            ++button;
            if (current == widget) {
                return static_cast<PGUIMenuTreeItem*>(it.Get());
            }
        }
    }
    return 0;
}

void PGUIMenuBar::DiscardButton(Toshi::TGUIWidget* button)
{
    if (button->GetParentWidget()) {
        button->GetParentWidget()->RemoveWidget(button);
    }
    m_oDiscardedButtons.InsertTail(button);
}

PGUIMenuBar* PGUIMenuBar::Clone() const
{
    return new PGUIMenuBar(*this);
}

Toshi::TClass PGUIMenuBar::m_sClass("PGUIMenuBar", &PGUIPanel::m_sClass, PGUIMenuBar::CreateObject, PGUIMenuBar::CreateObjectInPlace,
                                    PGUIMenuBar::InitialiseStatic, PGUIMenuBar::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIMenuBar::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIMenuBar;
}

Toshi::TObject* __stdcall PGUIMenuBar::CreateObject()
{
    return new PGUIMenuBar;
}

Toshi::TClass& PGUIMenuBar::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUIMenuBar::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = PGUIPanel::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIMenuBar"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Menu Bar"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(PGUIPanel::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIMenuBar::DeinitialiseStatic()
{
    delete ms_widget_info;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
}

// Selects the item's level of the menu and the button that shows the item
void PGUIMenuBar::SetSelectedItem(PGUIMenuTreeItem* item)
{
    m_pRootItem = item->GetParent();
    m_pSelectedItem = item;
    UpdateMenu();
    Toshi::TNodeList<PGUIItemData>::Iterator it(m_pRootItem->GetChildren().Begin());
    Toshi::TNodeList<PGUIItemData>::Iterator end(m_pRootItem->GetChildren().End());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator button(GetChildren().Begin());
    Toshi::TGUIWidget* selected = 0;
    for (; it != end; ++it) {
        if (it->GetState() & 4) {
            Toshi::TGUIWidget* current = button.Get();
            ++button;
            if (it == item) {
                selected = current;
            }
        }
    }
    m_pSelectedButton = selected;
    SetSelectedButton(selected);
}

PGUIMenuBar::PGUIMenuBar(const PGUIMenuBar& other)
    : PGUIPanel(other), m_pMenuTree(other.m_pMenuTree), m_pRootItem(other.m_pRootItem), m_pSelectedItem(0), m_pSelectedButton(0),
      m_oButtonListeners(this, OnButtonAction)
{
    m_pWidgetInfo = ms_widget_info;
}

// The selected button shows the focus of the whole bar
void PGUIMenuBar::UpdateSelection()
{
    if (m_pSelectedButton != 0) {
        m_pSelectedButton->SetFocused(IsFocused());
        m_pSelectedButton->Layout(-1, -1);
        m_pSelectedButton->Pack();
    }
}
