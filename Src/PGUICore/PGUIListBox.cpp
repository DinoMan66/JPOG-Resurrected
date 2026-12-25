// PGUIListBox accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "TGUIPropertySpecSimple.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "PGUISliderBar.h"
#include "PGUIListItem.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIListBox::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIListBox::ms_oPropertySet;

PGUIListBox::~PGUIListBox()
{
    m_oItemData.RemoveAll();
}

bool PGUIListBox::ManagesChildren() const
{
    return true;
}

bool PGUIListBox::AcceptsFocus() const
{
    return true;
}

// The list box takes the focus itself, whatever the focus came from
Toshi::TGUIWidget* PGUIListBox::AllowsFocus(Toshi::TGUIWidget* from)
{
    return this;
}

Toshi::TNodeList<PGUIItemData>* PGUIListBox::GetItemData()
{
    return &m_oItemData;
}

PGUIItemData* PGUIListBox::GetSelectedItem()
{
    return m_pSelectedItem;
}

PGUIListBox::SelectionMode PGUIListBox::GetSelectionMode() const
{
    return m_eSelectionMode;
}

bool PGUIListBox::GetHoverSelectMode() const
{
    return m_bHoverSelect;
}

Toshi::TGUIStyle* PGUIListBox::GetScrollBarStyle() const
{
    return m_pScrollBarStyle;
}

Toshi::TGUIStyle* PGUIListBox::GetListItemStyle() const
{
    return m_pListItemStyle;
}

PGUIItemData* PGUIListBox::GetBlankItem()
{
    return m_pBlankItem;
}

void PGUIListBox::SetBlankItem(PGUIItemData* item)
{
    m_pBlankItem = item;
}

void PGUIListBox::SetSelectionMode(SelectionMode mode)
{
    m_eSelectionMode = mode;
}

void PGUIListBox::SetHoverSelectMode(bool hover)
{
    m_bHoverSelect = hover;
}

void PGUIListBox::SetScrollBarPosition(int position)
{
    if (position == 0 || position == 1)
    {
        m_eScrollBarPosition = (Placement)position;
    }
}

void PGUIListBox::SetOrientation(int mode)
{
    if (mode == 0 || mode == 1 || mode == 2)
    {
        m_eArrangeMode = (ArrangeMode)mode;
    }

    PGUISliderBar* scrollBar = GetScrollBar();
    if (scrollBar != 0)
    {
        scrollBar->SetOrientation(mode);
    }
}

PGUISliderBar* PGUIListBox::GetScrollBar()
{
    if (m_bHasScrollBar)
    {
        // the scroll bar is the first child
        return (PGUISliderBar*)GetChildren().Head();
    }

    return 0;
}

bool PGUIListBox::IsScrollableBackward() const
{
    return IsState(STATE_SCROLLABLE_BACKWARD);
}

bool PGUIListBox::IsScrollableForward() const
{
    return IsState(STATE_SCROLLABLE_FORWARD);
}

void PGUIListBox::SetFirstItem(PGUIItemData* item)
{
    m_pFirstItem = item;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUIListBox::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUIListBox::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

bool PGUIListBox::IsItemVisible(PGUIItemData* item)
{
    return FindItemWidget(item) != 0;
}

void PGUIListBox::EnsureVisible(PGUIItemData* item)
{
    EnsureVisibleImpl(item);
    RefreshItemList();
}

void PGUIListBox::SelectItem(PGUIItemData* item)
{
    SelectItemImpl(item);
    RefreshItemList();
}

void PGUIListBox::RemoveItem(PGUIItemData* item)
{
    RemoveItemImpl(item);
    RefreshItemList();
}

void PGUIListBox::AddItem(PGUIItemData* item)
{
    AddItemImpl(item);
}

Toshi::TGUIWidgetInfo* PGUIListBox::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUIListBox::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

void PGUIListBox::RemoveAllItems()
{
    RemoveAllItemsImpl();
}

void PGUIListBox::SetScrollableBackward(bool value)
{
    SetState(STATE_SCROLLABLE_BACKWARD, value);
}

void PGUIListBox::SetScrollableForward(bool value)
{
    SetState(STATE_SCROLLABLE_FORWARD, value);
}

void PGUIListBox::SetListItemStyle(Toshi::TGUIStyle* style)
{
    m_pListItemStyle = style;
    DeleteItemList();
}

PPropertyValue PGUIListBox::Get_scrollbarpos_property() const
{
    return PPropertyValue((int)m_eScrollBarPosition);
}

PPropertyValue PGUIListBox::Get_orientation_property() const
{
    return PPropertyValue((int)m_eArrangeMode);
}

void PGUIListBox::Set_orientation_property(const PPropertyValue& value)
{
    SetOrientation(value.GetInteger());
}

bool PGUIListBox::Val_selectionmode_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT);
}

PPropertyValue PGUIListBox::Get_selectionmode_property() const
{
    return PPropertyValue((int)m_eSelectionMode);
}

void PGUIListBox::Set_selectionmode_property(const PPropertyValue& value)
{
    m_eSelectionMode = (SelectionMode)value.GetInteger();
}

bool PGUIListBox::Serialise(PProperties* properties)
{
    if (!TGUIWidget::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUIListBox::OnPointerMove(int x, int y)
{
    if (m_bHoverSelect) {
        SelectItemAtPoint(x, y);
    }
    return false;
}

bool PGUIListBox::Val_orientation_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && (value.GetInteger() == 0 || value.GetInteger() == 1
        || value.GetInteger() == 2);
}

bool PGUIListBox::Val_scrollbarpos_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && (value.GetInteger() == 0 || value.GetInteger() == 1);
}

void PGUIListBox::NotifyFocusLost(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to)
{
    if (m_pSelectedWidget) {
        m_pSelectedWidget->SetState(2, false);
    }
    TGUIWidget::NotifyFocusLost(from, to);
}

bool PGUIListBox::OnButtonRepeat(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonRepeat(event, doodad) == true) {
        return true;
    }
    if (DoButtonEvent(event, doodad)) {
        return true;
    }
    return false;
}

// The list item widgets are the children of the list box, starting at the first visible one
PGUIListItem* PGUIListBox::GetFirstItemWidget()
{
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widget(GetChildren().Begin());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widgetEnd(GetChildren().End());
    int i = 0;
    while (i < m_iFirstItemWidget) {
        if (widget == widgetEnd) {
            return 0;
        }
        i++;
        ++widget;
    }
    return static_cast<PGUIListItem*>(widget.Get());
}

// Deletes the item widgets that RefreshItemList created
void PGUIListBox::DeleteItemList()
{
    if (m_unkD4 == 0) {
        return;
    }
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widget(GetFirstItemWidget());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widgetEnd(GetChildren().End());
    while (widget != widgetEnd) {
        Toshi::TGUIWidget* itemWidget = widget.Get();
        ++widget;
        RemoveWidget(itemWidget);
        delete itemWidget;
    }
    m_unkD4 = 0;
}

PGUIListItem* PGUIListBox::FindItemWidget(PGUIItemData* target)
{
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widget(GetFirstItemWidget());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widgetEnd(GetChildren().End());
    Toshi::TNodeList<PGUIItemData>::Iterator item(m_pFirstItem);
    Toshi::TNodeList<PGUIItemData>::Iterator itemEnd(m_oItemData.End());
    for (; widget != widgetEnd && item != itemEnd; ++widget, ++item) {
        if (item.Get() == target) {
            return static_cast<PGUIListItem*>(widget.Get());
        }
    }
    return 0;
}

PGUIItemData* PGUIListBox::FindWidgetItem(PGUIListItem* target)
{
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widget(GetFirstItemWidget());
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widgetEnd(GetChildren().End());
    Toshi::TNodeList<PGUIItemData>::Iterator item(m_pFirstItem);
    Toshi::TNodeList<PGUIItemData>::Iterator itemEnd(m_oItemData.End());
    for (; widget != widgetEnd && item != itemEnd; ++widget, ++item) {
        if (widget.Get() == target) {
            return item.Get();
        }
    }
    return 0;
}

void PGUIListBox::AddItemImpl(PGUIItemData* item)
{
    m_oItemData.InsertTail(item);
    if (m_pFirstItem == 0) {
        m_pFirstItem = item;
    }
    if (m_pSelectedItem == 0) {
        SelectItemImpl(item);
    }
}

void PGUIListBox::RemoveAllItemsImpl()
{
    m_pSelectedItem = 0;
    m_pFirstItem = 0;
    while (!m_oItemData.IsEmpty()) {
        PGUIItemData* item = m_oItemData.Head();
        m_oItemData.Remove(item);
        delete item;
    }
}

// Sizes the list box so that rows x columns items fit inside its interior
void PGUIListBox::SizeToFit(int rows, int columns)
{
    RefreshItemList();
    int left;
    int top;
    int right;
    int bottom;
    GetComponentInteriorBBox(1, left, top, right, bottom);
    int width = columns * m_iItemWidth - right + GetWidth();
    int height = rows * m_iItemHeight - bottom + GetHeight();
    SetFixedSize(width, height);
}

bool PGUIListBox::Deserialise(const PProperties* properties)
{
    if (!TGUIWidget::Deserialise(properties)) {
        return false;
    }
    if (!m_oItemData.IsEmpty()) {
        SelectItemImpl(m_oItemData.Head());
        RefreshItemList();
    }
    return true;
}

PGUIListBox* PGUIListBox::Clone() const
{
    return new PGUIListBox(*this);
}

Toshi::TClass PGUIListBox::m_sClass("PGUIListBox", &Toshi::TGUIWidget::m_sClass, PGUIListBox::CreateObject, PGUIListBox::CreateObjectInPlace,
                                    PGUIListBox::InitialiseStatic, PGUIListBox::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUIListBox::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUIListBox;
}

Toshi::TObject* __stdcall PGUIListBox::CreateObject()
{
    return new PGUIListBox;
}

Toshi::TClass& PGUIListBox::GetClass() const
{
    return m_sClass;
}

// The list box makes its children from its items, so it neither loads nor saves them
bool PGUIListBox::DeserialiseChildren(const PProperties* properties)
{
    return true;
}

bool PGUIListBox::SerialiseChildren(PProperties* properties)
{
    return true;
}

// The names of the property values
static const char* const s_apszArrangeModeNames[] = { "horizontal", "vertical", "grid" };
static const char* const s_apszSelectionModeNames[] = { "None", "Enabled", "Disabled", "Any" };

// Copies the base class's properties and adds its own, then registers the class with the GUI
void __stdcall PGUIListBox::InitialiseStatic()
{
    int sortHint = 0;
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = Toshi::TGUIWidget::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }

    Toshi::TGUIPropertySpec* spec;
    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("orientation"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIListBox::Set_orientation_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIListBox::Get_orientation_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 3, s_apszArrangeModeNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("scrollbarpos"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIListBox::Set_scrollbarpos_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIListBox::Get_scrollbarpos_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 2, ms_paPlacementNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("selectionmode"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIListBox::Set_selectionmode_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIListBox::Get_selectionmode_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 4, s_apszSelectionModeNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("scrollbarstyle"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIListBox::Set_scrollbarstyle_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIListBox::Get_scrollbarstyle_property),
        PPropertyValue::TYPE_TPCSTRING, true, &m_sClass, sortHint++, &PGUISliderBar::m_sClass);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("listitemstyle"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUIListBox::Set_listitemstyle_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUIListBox::Get_listitemstyle_property),
        PPropertyValue::TYPE_TPCSTRING, true, &m_sClass, sortHint++, &PGUIListItem::m_sClass);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("bucket"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("scrollback"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("scrollforward"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("effect"));
    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("scrollableback"), STATE_SCROLLABLE_BACKWARD));
    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("scrollableforward"), STATE_SCROLLABLE_FORWARD));
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUIListBox"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("List Box"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUIListBox::DeinitialiseStatic()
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

// The copy has copies of the items
PGUIListBox::PGUIListBox(const PGUIListBox& other)
    : TGUIWidget(other), m_oItemChangeEmitter(this), m_oSelectEmitter(this), m_eArrangeMode(other.m_eArrangeMode),
      m_eScrollBarPosition(other.m_eScrollBarPosition), m_pScrollBarStyle(0), m_pListItemStyle(other.m_pListItemStyle),
      m_pBlankItem(other.m_pBlankItem != 0 ? other.m_pBlankItem->Clone() : 0), m_pFirstItem(0), m_pSelectedItem(0), m_unkD4(0),
      m_iNumVisibleItems(0), m_unkDC(0), m_iColumnCount(0), m_iFirstItemWidget(0),
      m_bHasScrollBar(false), m_bHoverSelect(other.m_bHoverSelect), m_eSelectionMode(other.m_eSelectionMode), m_iItemWidth(0), m_iItemHeight(0)
{
    SetScrollBarStyle(other.m_pScrollBarStyle);
    for (Toshi::TNodeList<PGUIItemData>::Iterator it = other.m_oItemData.Begin(); it != other.m_oItemData.End(); ++it) {
        m_oItemData.InsertTail(it->Clone());
    }
    if (m_oItemData.IsEmpty()) {
        m_pFirstItem = 0;
        m_pSelectedItem = 0;
    } else {
        m_pFirstItem = m_oItemData.Head();
        m_pSelectedItem = m_oItemData.Head();
    }
}
