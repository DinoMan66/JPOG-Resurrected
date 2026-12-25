// PGUIMenuTree accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "PGUIMenuTree.h"
#include "PGUIItemChangeEvent.h"
#include "TNewDelete.h"
#include "PGUIItemData.h"
#include "PGUIMenuDialog.h"
#include "TGUIScreen.h"
#include "TGUIPropertySpec.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIMenuTree::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIMenuTree::ms_oPropertySet;

PGUIMenuTree::~PGUIMenuTree()
{
    delete m_pRootItem;
    for (int i = 0; i < m_oMenus.Count(); i++) {
        delete m_oMenus[i];
    }
}

Toshi::TGUIInterface* PGUIMenuTree::GetInterface() const
{
    return m_pInterface;
}

void PGUIMenuTree::SetInterface(Toshi::TGUIInterface* gui)
{
    m_pInterface = gui;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIMenuTree::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIMenuTree::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

bool PGUIMenuTree::Serialise(PProperties* properties)
{
    if (!TGUIDeserialisable::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIMenuTree::Deserialise(const PProperties* properties)
{
    if (!TGUIDeserialisable::Deserialise(properties)) {
        return false;
    }
    return true;
}

PGUIMenuTreeItem* PGUIMenuTree::GetSelectedItem() const
{
    return m_pSelectedItem;
}

PGUIMenuTreeItem* PGUIMenuTree::GetRootItem()
{
    return m_pRootItem;
}

bool PGUIMenuTree::IsInvoked()
{
    return m_bInvoked;
}

Toshi::TGUIScreen* PGUIMenuTree::GetScreen() const
{
    return m_pScreen;
}

int PGUIMenuTree::GetScreenMarginBottom() const
{
    return m_iMarginBottom;
}

int PGUIMenuTree::GetScreenMarginTop() const
{
    return m_iMarginTop;
}

int PGUIMenuTree::GetScreenMarginRight() const
{
    return m_iMarginRight;
}

int PGUIMenuTree::GetScreenMarginLeft() const
{
    return m_iMarginLeft;
}

void PGUIMenuTree::SetScreenMarginBottom(int margin)
{
    m_iMarginBottom = margin;
}

void PGUIMenuTree::SetScreenMarginTop(int margin)
{
    m_iMarginTop = margin;
}

void PGUIMenuTree::SetScreenMarginRight(int margin)
{
    m_iMarginRight = margin;
}

void PGUIMenuTree::SetScreenMarginLeft(int margin)
{
    m_iMarginLeft = margin;
}

void PGUIMenuTree::SetScreenMargins(int left, int right, int top, int bottom)
{
    m_iMarginLeft = left;
    m_iMarginRight = right;
    m_iMarginTop = top;
    m_iMarginBottom = bottom;
}

PGUIMenuDialog* PGUIMenuTree::GetCurrentMenu()
{
    // the current menu is the second entry from the top of the stack
    if (m_oMenus.Count() >= 2)
    {
        return m_oMenus[m_oMenus.Count() - 2];
    }

    return 0;
}

void PGUIMenuTree::SetScreen(Toshi::TGUIScreen* screen)
{
    if (m_pScreen != screen) {
        if (m_pScreen && m_bInvoked) {
            RemoveMenus();
        }
        m_pScreen = screen;
        if (screen && m_bInvoked) {
            AddMenus();
        }
    }
}

void PGUIMenuTree::RemoveMenus()
{
    for (int i = 0; i < m_oMenus.Count(); i++) {
        PGUIMenuDialog* menu = m_oMenus[i];
        if (menu && menu->GetParentWidget()) {
            menu->GetParentWidget()->RemoveWidget(menu);
        }
    }
}

void PGUIMenuTree::AddMenus()
{
    for (int i = 0; i < m_oMenus.Count(); i++) {
        PGUIMenuDialog* menu = m_oMenus[i];
        if (menu && menu->GetParentWidget() == 0) {
            m_pScreen->AddWidget(menu, false);
        }
    }
}

void PGUIMenuTree::DiscardDialog(PGUIMenuDialog* dialog)
{
    if (dialog->GetParentWidget()) {
        dialog->GetParentWidget()->RemoveWidget(dialog);
    }
    m_oDiscardedDialogs.InsertTail(dialog);
}

// Invokes the menu of the index-th child of the root item
bool PGUIMenuTree::InvokeMenu(int index, int arg1, int arg2)
{
    Toshi::TNodeList<PGUIItemData>::Iterator it(m_pRootItem->GetChildren().Begin());
    for (int i = 0; i < index; i++) {
        ++it;
    }
    return InvokeMenu(static_cast<PGUIMenuTreeItem*>(it.Get()), arg1, arg2);
}

// Sets the masked state bits on every item from 'from' up the parent chain to (not including) 'to'
void PGUIMenuTree::PropagateState(unsigned int mask, unsigned int value, PGUIMenuTreeItem* from, PGUIMenuTreeItem* to)
{
    for (; from != to; from = from->GetParent()) {
        from->SetState(mask, value);
    }
    UpdateMenu(0);
}

Toshi::TClass PGUIMenuTree::m_sClass("PGUIMenuTree", &Toshi::TGUIDeserialisable::m_sClass, PGUIMenuTree::CreateObject, PGUIMenuTree::CreateObjectInPlace,
                                     PGUIMenuTree::InitialiseStatic, PGUIMenuTree::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIMenuTree::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIMenuTree;
}

Toshi::TObject* __stdcall PGUIMenuTree::CreateObject()
{
    return new PGUIMenuTree;
}

Toshi::TClass& PGUIMenuTree::GetClass() const
{
    return m_sClass;
}

PGUIMenuTree* PGUIMenuTree::Clone() const
{
    return new (tmalloc(sizeof(PGUIMenuTree), 0, -1)) PGUIMenuTree(*this);
}

// Frees the property specs that InitialiseStatic made
void __stdcall PGUIMenuTree::DeinitialiseStatic()
{
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
}

// The menu tree hands the screen's input straight back to the screen
bool PGUIMenuTree::DoButtonRepeat(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    return m_pScreen->DoButtonRepeat(event, doodad);
}

bool PGUIMenuTree::DoButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    return m_pScreen->DoButtonRelease(event, doodad);
}

bool PGUIMenuTree::DoAxisMove(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    return m_pScreen->DoAxisMove(event, doodad);
}

bool PGUIMenuTree::DoPointerMove(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (!m_pScreen->UpdatePointerPosition(event, doodad)) {
        return false;
    }
    return true;
}

void PGUIMenuTree::CancelMenu()
{
    m_pScreen->PopInputManager(this);
    RemoveMenus();
    m_bInvoked = false;
}

void PGUIMenuTree::DeselectMenu()
{
    if (m_unk18 != 0) {
        m_pSelectedItem = 0;
        Toshi::PGUIItemChangeEvent event;
        event.m_pItem = m_pSelectedItem;
        m_unk88.Throw(event);
        UpdateMenu(0);
    }
}

void __stdcall PGUIMenuTree::InitialiseStatic()
{
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
}

// Walks the whole tree, the root item included; see PGUIMenuTreeItem::RecurseTree
void PGUIMenuTree::RecurseTree(bool (__stdcall* enter)(PGUIMenuTreeItem*, void*), bool (__stdcall* leave)(PGUIMenuTreeItem*, void*),
                               bool (__stdcall* filter)(PGUIMenuTreeItem*, void*), void* data)
{
    if (filter == 0 || filter(m_pRootItem, data) == true) {
        if (enter != 0) {
            enter(m_pRootItem, data);
        }
        m_pRootItem->RecurseTree(enter, leave, filter, data);
        if (leave != 0) {
            leave(m_pRootItem, data);
        }
    }
}

// Clears the state bits that no child has: an item with children has a masked bit only when one of them has it
unsigned int PGUIMenuTree::PropagateState(unsigned int mask, PGUIMenuTreeItem* item)
{
    if (item->GetChildren().IsEmpty()) {
        return item->GetState();
    }
    unsigned int state = item->GetState() & ~mask;
    Toshi::TNodeList<PGUIItemData>::Iterator it(item->GetChildren().Begin());
    Toshi::TNodeList<PGUIItemData>::Iterator end(item->GetChildren().End());
    for (; it != end; ++it) {
        state |= PropagateState(mask, static_cast<PGUIMenuTreeItem*>(it.Get())) & mask;
    }
    item->SetState(state);
    return state;
}

// How many SetSelectedItem calls are running: the listeners of the item change event can call it again
static int s_iSelectionDepth;

void PGUIMenuTree::SetSelectedItem(PGUIMenuTreeItem* item)
{
    s_iSelectionDepth++;
    if (s_iSelectionDepth < 4) {
        m_bUnk64 = true;
        PGUIMenuTreeItem* previous = m_pSelectedItem;
        m_pSelectedItem = item;
        m_unk18 = item->GetParent();
        if (m_bInvoked) {
            Toshi::PGUIItemChangeEvent event;
            event.m_pItem = item;
            m_unk88.Throw(event);
            m_pSelectedItem = item;
            m_unk18 = item->GetParent();
            UpdateMenu(previous);
        }
        m_bUnk64 = false;
        DoRolloverUpdate();
        s_iSelectionDepth--;
    } else {
        m_bUnk64 = false;
    }
}
