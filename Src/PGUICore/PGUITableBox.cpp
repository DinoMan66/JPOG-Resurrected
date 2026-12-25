// PGUITableBox accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "TGUIPropertySpecSimple.h"
#include "PGUITableBox.h"
#include "TMemory.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TSystem.h"
#include "TGUIInterface.h"
#include "TGUIStateVarInfo.h"

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUITableBox::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUITableBox::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUITableBox::ms_widget_info;

const Toshi::TGUIWidgetInfo* PGUITableBox::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

bool PGUITableBox::AcceptsFocus() const
{
    return true;
}

Toshi::TNodeList<PGUIRowData>* PGUITableBox::GetItemData()
{
    return &m_oRows;
}

PGUIRowData* PGUITableBox::GetSelectedItem()
{
    return m_pSelectedRow;
}

PGUITableBox::SelectionMode PGUITableBox::GetSelectionMode() const
{
    return m_eSelectionMode;
}

bool PGUITableBox::GetHoverSelectMode() const
{
    return m_bHoverSelect;
}

int PGUITableBox::GetColumnCount() const
{
    return m_iColumnCount;
}

void PGUITableBox::SetSelectionMode(SelectionMode mode)
{
    m_eSelectionMode = mode;
}

void PGUITableBox::SetHoverSelectMode(bool hover)
{
    m_bHoverSelect = hover;
}

bool PGUITableBox::IsScrollableBackward() const
{
    return IsState(STATE_SCROLLABLE_BACKWARD);
}

void PGUITableBox::SetFirstItem(PGUIRowData* row)
{
    m_pFirstRow = row;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUITableBox::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUITableBox::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

bool PGUITableBox::Val_selectionmode_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT);
}

PPropertyValue PGUITableBox::Get_selectionmode_property() const
{
    return PPropertyValue((int)m_eSelectionMode);
}

void PGUITableBox::Set_selectionmode_property(const PPropertyValue& value)
{
    m_eSelectionMode = (SelectionMode)value.GetInteger();
}

bool PGUITableBox::Val_columns_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT);
}

PPropertyValue PGUITableBox::Get_columns_property() const
{
    return PPropertyValue(m_iColumnCount);
}

void PGUITableBox::Set_columns_property(const PPropertyValue& value)
{
    m_iColumnCount = value.GetInteger();
}

bool PGUITableBox::Serialise(PProperties* properties)
{
    if (!PGUIPanel::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUITableBox::Deserialise(const PProperties* properties)
{
    if (!PGUIPanel::Deserialise(properties)) {
        return false;
    }
    return true;
}

bool PGUITableBox::IsScrollableForward() const
{
    return IsState(STATE_SCROLLABLE_FORWARD);
}

void PGUITableBox::SetScrollableBackward(bool value)
{
    SetState(STATE_SCROLLABLE_BACKWARD, value);
}

void PGUITableBox::SetScrollableForward(bool value)
{
    SetState(STATE_SCROLLABLE_FORWARD, value);
}

void PGUITableBox::EnsureVisible(PGUIRowData* row)
{
    EnsureVisibleImpl(row);
    RefreshItemList();
}

void PGUITableBox::SelectItem(PGUIRowData* row)
{
    SelectItemImpl(row);
    RefreshItemList();
}

void PGUITableBox::RemoveAllItems()
{
    RemoveAllItemsImpl();
    RefreshItemList();
}

void PGUITableBox::RemoveItem(PGUIRowData* row)
{
    RemoveItemImpl(row);
    RefreshItemList();
}

void PGUITableBox::AddItem(PGUIRowData* row)
{
    AddItemImpl(row);
}

void PGUITableBox::NotifyFocusGained(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to)
{
    TGUIWidget::NotifyFocusGained(from, to);
}

void PGUITableBox::NotifyFocusLost(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to)
{
    TGUIWidget::NotifyFocusLost(from, to);
}

bool PGUITableBox::OnPointerMove(int x, int y)
{
    if (m_bHoverSelect) {
        SelectItemAtPoint(x, y);
    }
    return false;
}

bool PGUITableBox::OnButtonRepeat(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonRepeat(event, doodad) == true) {
        return true;
    }
    if (DoButtonEvent(event, doodad)) {
        return true;
    }
    return false;
}

void PGUITableBox::AddItemImpl(PGUIRowData* row)
{
    m_oRows.InsertTail(row);
    if (m_pFirstRow == 0) {
        m_pFirstRow = row;
    }
    if (m_pSelectedRow == 0) {
        SelectItemImpl(row);
    }
}

void PGUITableBox::RemoveAllItemsImpl()
{
    m_pFirstRow = 0;
    m_unkC4 = 0;
    m_pSelectedRow = 0;
    while (!m_oRows.IsEmpty()) {
        PGUIRowData* row = m_oRows.Head();
        m_oRows.Remove(row);
        delete row;
    }
    SelectItemImpl(0);
}

// Remembers the width of every column widget
void PGUITableBox::UpdateWidgetWidths()
{
    if (m_iColumnCount == 0 || m_ppStampWidgets == 0 || m_piColumnWidths == 0) {
        return;
    }
    Toshi::TNodeList<Toshi::TGUIWidget>::Iterator widget(GetChildren().Begin());
    for (int i = 0; i < m_iColumnCount; ++widget) {
        m_piColumnWidths[i++] = widget->GetWidth();
    }
}

bool PGUITableBox::IsItemVisible(PGUIRowData* row)
{
    if (m_pFirstRow == 0) {
        return false;
    }
    Toshi::TNodeList<PGUIRowData>::Iterator it(m_pFirstRow);
    Toshi::TNodeList<PGUIRowData>::Iterator end(m_oRows.End());
    int i = 0;
    for (; it != end && i < m_iNumVisibleRows; ++it, i++) {
        if (it.Get() == row) {
            return true;
        }
    }
    return false;
}

// Creates the arrays that hold one stamp widget and one width per column
void PGUITableBox::Initialise()
{
    if (m_ppStampWidgets == 0) {
        m_ppStampWidgets = (Toshi::TGUIWidget**)tmalloc(m_iColumnCount * 4, 0, -1);
        m_piColumnWidths = (int*)tmalloc(m_iColumnCount * 4, 0, -1);
        RemoveStampWidgets();
    }
}

void PGUITableBox::InsertStampWidgets()
{
    if (m_ppStampWidgets != 0) {
        for (int i = 0; i < m_iColumnCount; i++) {
            AddWidget(m_ppStampWidgets[i], false);
        }
    }
}

PGUITableBox* PGUITableBox::Clone() const
{
    return new PGUITableBox(*this);
}

Toshi::TClass PGUITableBox::m_sClass("PGUITableBox", &PGUIPanel::m_sClass, PGUITableBox::CreateObject, PGUITableBox::CreateObjectInPlace,
                                     PGUITableBox::InitialiseStatic, PGUITableBox::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUITableBox::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUITableBox;
}

Toshi::TObject* __stdcall PGUITableBox::CreateObject()
{
    return new PGUITableBox;
}

Toshi::TClass& PGUITableBox::GetClass() const
{
    return m_sClass;
}

// The names of the property values
static const char* const s_apszSelectionModeNames[] = { "None", "Enabled", "Disabled", "Any" };

// Copies the base class's properties and adds its own, then registers the class with the GUI
void __stdcall PGUITableBox::InitialiseStatic()
{
    int sortHint = 0;
    ms_oPropertySet = new Toshi::TArray<Toshi::TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>;
    for (Toshi::TArray<Toshi::TGUIPropertySpec*>::Iterator it = PGUIPanel::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        Toshi::TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }

    Toshi::TGUIPropertySpec* spec;
    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("columns"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUITableBox::Set_columns_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUITableBox::Get_columns_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("selectionmode"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUITableBox::Set_selectionmode_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUITableBox::Get_selectionmode_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 4, s_apszSelectionModeNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("bucket"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("scrollback"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("scrollforward"));
    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("scrollableback"), STATE_SCROLLABLE_BACKWARD));
    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("scrollableforward"), STATE_SCROLLABLE_FORWARD));
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUITableBox"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Table Box"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(PGUIPanel::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUITableBox::DeinitialiseStatic()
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

// The copy has copies of the rows and of the stamp widgets; its first row is selected
PGUITableBox::PGUITableBox(const PGUITableBox& other)
    : PGUIPanel(other), m_oRowChangeEmitter(this), m_oRowSelectEmitter(this), m_iColumnCount(other.m_iColumnCount), m_pFirstRow(0),
      m_pSelectedRow(0), m_iNumVisibleRows(0), m_iOrientation(other.m_iOrientation), m_bHoverSelect(other.m_bHoverSelect),
      m_eSelectionMode(other.m_eSelectionMode)
{
    for (Toshi::TNodeList<PGUIRowData>::Iterator it = other.m_oRows.Begin(); it != other.m_oRows.End(); ++it) {
        m_oRows.InsertTail(it->Clone());
    }
    if (m_oRows.IsEmpty()) {
        m_pFirstRow = 0;
        m_pSelectedRow = 0;
    } else {
        m_pFirstRow = m_oRows.Head();
        m_pSelectedRow = m_oRows.Head();
    }
    if (other.m_ppStampWidgets != 0) {
        m_ppStampWidgets = static_cast<TGUIWidget**>(tmalloc(m_iColumnCount * sizeof(TGUIWidget*), 0, -1));
        m_piColumnWidths = static_cast<int*>(tmalloc(m_iColumnCount * sizeof(int), 0, -1));
        for (int i = 0; i < m_iColumnCount; i++) {
            m_ppStampWidgets[i] = other.m_ppStampWidgets[i]->Clone();
        }
    } else {
        m_ppStampWidgets = 0;
        m_piColumnWidths = 0;
    }
    SelectItemImpl(m_pFirstRow);
}
