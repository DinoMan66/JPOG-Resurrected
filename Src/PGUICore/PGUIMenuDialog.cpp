// PGUIMenuDialog accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "PGUIMenuDialog.h"
#include "PGUIMenuTree.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIMenuDialog::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIMenuDialog::ms_oPropertySet;

PGUIMenuDialog::~PGUIMenuDialog()
{
}

bool PGUIMenuDialog::AcceptsFocus() const
{
    return true;
}

PGUIMenuTreeItem* PGUIMenuDialog::GetRootItem() const
{
    return m_pRootItem;
}

Toshi::TGUIWidget* PGUIMenuDialog::GetSelectedButton()
{
    return m_pSelectedButton;
}

void PGUIMenuDialog::SetDisplayMode(PGUIMenuTreeItemStyle::DisplayLevel level)
{
    m_eDisplayLevel = level;
}

void PGUIMenuDialog::SetMenuTree(PGUIMenuTree* tree)
{
    m_pMenuTree = tree;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIMenuDialog::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIMenuDialog::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

Toshi::TGUIWidgetInfo* PGUIMenuDialog::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIMenuDialog::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

void PGUIMenuDialog::NotifyFocusGained(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to)
{
    TGUIWindow::NotifyFocusGained(from, to);
}

void PGUIMenuDialog::NotifyFocusLost(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to)
{
    TGUIWindow::NotifyFocusLost(from, to);
}

bool PGUIMenuDialog::OnButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    return TGUIWidget::OnButtonRelease(event, doodad);
}

bool PGUIMenuDialog::Serialise(PProperties* properties)
{
    if (!PGUIDialog::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIMenuDialog::Deserialise(const PProperties* properties)
{
    if (!PGUIDialog::Deserialise(properties)) {
        return false;
    }
    return true;
}

// Items that have bit 2 of the state set are the ones shown as buttons of the dialog
PGUIMenuTreeItem* PGUIMenuDialog::GetItemAtIndex(int index) const
{
    Toshi::TNodeList<PGUIItemData>::Iterator it(m_pRootItem->GetChildren().Begin());
    Toshi::TNodeList<PGUIItemData>::Iterator end(m_pRootItem->GetChildren().End());
    for (; it != end; ++it) {
        if (it->GetState() & 4) {
            if (index-- == 0) {
                return static_cast<PGUIMenuTreeItem*>(it.Get());
            }
        }
    }
    return 0;
}

// The buttons are the children of the menu panel, in the same order as the shown items
PGUIMenuTreeItem* PGUIMenuDialog::FindItemData(Toshi::TGUIWidget* widget)
{
    Toshi::TNodeList<PGUIItemData>::Iterator it(m_pRootItem->GetChildren().Begin());
    Toshi::TNodeList<PGUIItemData>::Iterator end(m_pRootItem->GetChildren().End());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator button(m_pMenuPanel->GetChildren().Begin());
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

void PGUIMenuDialog::Pack()
{
    PGUIDialog::Pack();

    if (GetStyle() != 0)
    {
        SetComponentBBox(0, 0, 0, GetWidth(), GetHeight());
        SetComponentBBox(1, 0, 0, GetWidth(), GetHeight());
    }

    SetValidated(true);
}

// Up and down on the pad scroll the menu tree
bool PGUIMenuDialog::OnButtonRepeat(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonRepeat(event, doodad) == true) {
        return true;
    }
    if (doodad & 0x200) {
        m_pMenuTree->ScrollMenu(-1);
        return true;
    }
    if (doodad & 0x800) {
        m_pMenuTree->ScrollMenu(1);
        return true;
    }
    return false;
}

void PGUIMenuDialog::DiscardButton(Toshi::TGUIWidget* button)
{
    if (button->GetParentWidget()) {
        button->GetParentWidget()->RemoveWidget(button);
    }
    m_oDiscardedButtons.InsertTail(button);
}

PGUIMenuDialog* PGUIMenuDialog::Clone() const
{
    return new PGUIMenuDialog(*this);
}

Toshi::TClass PGUIMenuDialog::m_sClass("PGUIMenuDialog", &PGUIDialog::m_sClass, PGUIMenuDialog::CreateObject, PGUIMenuDialog::CreateObjectInPlace,
                                       PGUIMenuDialog::InitialiseStatic, PGUIMenuDialog::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIMenuDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIMenuDialog;
}

Toshi::TObject* __stdcall PGUIMenuDialog::CreateObject()
{
    return new PGUIMenuDialog;
}

Toshi::TClass& PGUIMenuDialog::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties, then registers the class with the GUI
void __stdcall PGUIMenuDialog::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = PGUIDialog::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("menubackground"));
    ms_widget_info->AddInputAction(0x2);
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIMenuDialog"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Menu Dialog"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(PGUIDialog::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIMenuDialog::DeinitialiseStatic()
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

void PGUIMenuDialog::SetRootItem(PGUIMenuTreeItem* item)
{
    m_pRootItem = item;
    m_pSelectedItem = 0;
    UpdateMenu();
    SetSelectedButton(0);
}

PGUIMenuDialog::PGUIMenuDialog(const PGUIMenuDialog& other)
    : PGUIDialog(other), m_pMenuTree(other.m_pMenuTree), m_pRootItem(0), m_pSelectedItem(0), m_pSelectedButton(0), m_pMenuPanel(0),
      m_unkC4(0), m_unkC8(0), m_unkCC(0), m_eDisplayLevel(other.m_eDisplayLevel), m_oButtonListeners(this, OnButtonAction)
{
}
