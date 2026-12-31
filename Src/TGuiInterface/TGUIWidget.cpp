// Z:\Toshi\Source\TGUI - TGUIWidget. The original file name is not in the binary's strings.
// Only the accessors, InitialiseStatic and the class boilerplate are written so far.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
// The property spec header comes before the class headers: TGUIDeserialisable is still only declared
// when its Setter/Getter member pointer types are formed, so they take the 8-byte form that
// TGUIPropertySpecSimple.cpp and the binary use (InitialiseStatic passes each one as two words).
#include "TGUIPropertySpecSimple.h"
#include "TGUIWidget.h"
#include "TGUIWidgetInfo.h"
#include "TGUIWidgetInputEvent.h"
#include "TGUILayoutManager.h"
#include "TGUIRectangle.h"
#include "TGUIStyle.h"
#include "TGUITextureSection.h"
#include "TGUIScreen.h"
#include "TGUIWindow.h"
#include "TGUIInterface.h"
#include "TSystem.h"
#include "PPropertyValue.h"
#include "TGUIComponentCache.h"
#include "TGUIWidgetPaintEvent.h"
#include "PProperties.h"
#include "TCString.h"

namespace Toshi {

void TGUIWidget::GetBBox(TGUIRectangle& box) const
{
    box = TGUIRectangle(m_sX, m_sY, m_sWidth, m_sHeight);
}

// Centres the widget in its parent
void TGUIWidget::SetPositionCenter()
{
    int parentWidth = m_pParent->GetWidth();
    int parentHeight = m_pParent->GetHeight();
    SetPosition((parentWidth - GetWidth()) / 2, (parentHeight - GetHeight()) / 2);
}

// Is the point inside the widget? The point is given in the parent's coordinates and returned relative to the widget
bool TGUIWidget::HitTest(int x, int y, int& localX, int& localY)
{
    int relativeX = x - m_sX;
    int relativeY = y - m_sY;
    if (relativeX >= 0 && relativeX < m_sWidth && relativeY >= 0 && relativeY < m_sHeight) {
        localX = relativeX;
        localY = relativeY;
        return true;
    }
    return false;
}

// Setting a position twice to the same value changes nothing
void TGUIWidget::SetPosition(int x, int y)
{
    if (m_sX != x || m_sY != y)
    {
        m_sX = x;
        m_sY = y;
    }
}

void TGUIWidget::SetFixedSize(int width, int height)
{
    if (m_sWidth != width || m_sHeight != height) {
        m_bValidated = false;
    }
    m_sWidth = width;
    m_sHeight = height;
    m_eSizeModeHoriz = SIZE_MODE_0;
    m_eSizeModeVert = SIZE_MODE_0;
}

void TGUIWidget::SetFixedHeight(int height)
{
    if (m_sHeight != height) {
        m_bValidated = false;
    }
    m_sHeight = height;
    m_eSizeModeVert = SIZE_MODE_0;
}

void TGUIWidget::SetFixedWidth(int width)
{
    if (m_sWidth != width) {
        m_bValidated = false;
    }
    m_sWidth = width;
    m_eSizeModeHoriz = SIZE_MODE_0;
}

// The height and width only change while the widget's size is not fixed
void TGUIWidget::SetHeight(int height)
{
    if (m_eSizeModeVert == SIZE_MODE_0) {
        return;
    }
    if (m_sHeight != height) {
        m_bValidated = false;
    }
    m_sHeight = height;
}

void TGUIWidget::SetWidth(int width)
{
    if (m_eSizeModeHoriz == SIZE_MODE_0) {
        return;
    }
    if (m_sWidth != width) {
        m_bValidated = false;
    }
    m_sWidth = width;
}

// A widget can be resized or moved by its layout unless its parent has a layout manager
bool TGUIWidget::CanResizeHoriz() const
{
    return m_eSizeModeHoriz == SIZE_MODE_0
        || (m_eSizeModeHoriz == SIZE_MODE_2 && (m_pParent == 0 || m_pParent->GetLayoutManager() == 0));
}

bool TGUIWidget::CanResizeVert() const
{
    return m_eSizeModeVert == SIZE_MODE_0
        || (m_eSizeModeVert == SIZE_MODE_2 && (m_pParent == 0 || m_pParent->GetLayoutManager() == 0));
}

bool TGUIWidget::IsDescendantOf(const TGUIWidget* ancestor) const
{
    for (const TGUIWidget* widget = m_pParent; widget != 0; widget = widget->m_pParent) {
        if (widget == ancestor) {
            return true;
        }
    }
    return false;
}

// The window is the closest widget (this one included) that is a TGUIWindow
TGUIWindow* TGUIWidget::GetWindow()
{
    for (TGUIWidget* widget = this; widget != 0; widget = widget->m_pParent) {
        if (widget->IsA(TGUIWindow::m_sClass)) {
            return (TGUIWindow*)widget;
        }
    }
    return 0;
}

// The widget and everything below it give up the focus
void TGUIWidget::RemoveFocus()
{
    SetState(STATE_FOCUSED, 0u);
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator end = m_oChildren.End();
    for (; it != end; ++it) {
        it->RemoveFocus();
    }
}

// The screen is told that this widget lost the focus
void TGUIWidget::NotifyFocusLost(TGUIWidget* from, TGUIWidget* to)
{
    GetScreen()->ReleaseFocus(this);
}

// Nothing to do here; the windows and some widgets of PGUICore pass the focus on
void TGUIWidget::NotifyFocusGained(TGUIWidget* from, TGUIWidget* to)
{
}

void TGUIWidget::RequestFocus()
{
    GetScreen()->ChangeWidgetFocus(this, false);
}

// The screen is the closest widget (this one included) that is a TGUIScreen
TGUIScreen* TGUIWidget::GetScreen()
{
    for (TGUIWidget* widget = this; widget != 0; widget = widget->m_pParent) {
        if (widget->IsA(TGUIScreen::m_sClass)) {
            return (TGUIScreen*)widget;
        }
    }
    return 0;
}

// A widget without a style has no margins
void TGUIWidget::GetMargins(int& left, int& right, int& top, int& bottom)
{
    if (m_pStyle != 0) {
        m_pStyle->GetMargins(left, right, top, bottom);
    } else {
        left = 0;
        right = 0;
        top = 0;
        bottom = 0;
    }
}

// The interior is the widget's size without the style's margins
void TGUIWidget::GetInteriorSize(int& width, int& height) const
{
    if (m_pStyle == 0) {
        width = m_sWidth;
        height = m_sHeight;
    } else {
        width = m_sWidth - m_pStyle->GetMarginLeft() - m_pStyle->GetMarginRight();
        height = m_sHeight - m_pStyle->GetMarginTop() - m_pStyle->GetMarginBottom();
    }
}

// Only widgets with a calculated size mode are resized
void TGUIWidget::SetSize(int width, int height)
{
    if (m_eSizeModeHoriz == SIZE_MODE_0 || m_eSizeModeVert == SIZE_MODE_0) {
        return;
    }
    if (m_sWidth != width || m_sHeight != height) {
        m_bValidated = false;
    }
    m_sWidth = width;
    m_sHeight = height;
}

// The widget owns its layout manager
void TGUIWidget::SetLayoutManager(TGUILayoutManager* manager)
{
    if (m_pLayoutManager)
    {
        delete m_pLayoutManager;
    }
    m_pLayoutManager = manager;
}

TGUIWidgetInfo* TGUIWidget::ms_widget_info;
TPCString* TGUIWidget::ms_paDirectionName;
TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* TGUIWidget::ms_oPropertySetOrdered;
TArray<TGUIPropertySpec*>* TGUIWidget::ms_oPropertySet;

int TGUIWidget::GetInteriorWidth() const
{
    const TGUIStyle* style = m_pStyle;
    int width = m_sWidth;
    if (style)
    {
        width = width - style->GetMarginLeft() - style->GetMarginRight();
    }
    return width;
}

int TGUIWidget::GetInteriorHeight() const
{
    const TGUIStyle* style = m_pStyle;
    int height = m_sHeight;
    if (style)
    {
        height = height - style->GetMarginTop() - style->GetMarginBottom();
    }
    return height;
}

bool TGUIWidget::OnPointerExit()
{
    SetState(STATE_ROLLOVER, 0u);
    return false;
}

// The input handlers first offer the event to the listeners of the input emitter
bool TGUIWidget::OnButtonRepeat(TInputInterface::InputEvent* event, int doodad)
{
    TGUIWidgetInputEvent message;
    message.m_pEvent = event;
    message.m_bHandled = false;
    m_oInputEmitter.Throw(message);
    if (message.m_bHandled)
    {
        return true;
    }
    return false;
}

bool TGUIWidget::OnButtonRelease(TInputInterface::InputEvent* event, int doodad)
{
    TGUIWidgetInputEvent message;
    message.m_pEvent = event;
    message.m_bHandled = false;
    m_oInputEmitter.Throw(message);
    if (message.m_bHandled)
    {
        return true;
    }
    return false;
}

bool TGUIWidget::OnButtonHit(TInputInterface::InputEvent* event, int doodad)
{
    TGUIWidgetInputEvent message;
    message.m_pEvent = event;
    message.m_bHandled = false;
    m_oInputEmitter.Throw(message);
    if (message.m_bHandled)
    {
        return true;
    }
    return false;
}

bool TGUIWidget::OnAxisMove(TInputInterface::InputEvent* event, int doodad)
{
    TGUIWidgetInputEvent message;
    message.m_pEvent = event;
    message.m_bHandled = false;
    m_oInputEmitter.Throw(message);
    if (message.m_bHandled)
    {
        return true;
    }
    return false;
}

bool TGUIWidget::OnPointerMove(int x, int y)
{
    return false;
}

bool TGUIWidget::OnPointerEnter()
{
    const unsigned int rollover = STATE_ROLLOVER;
    SetState(rollover, rollover);
    return false;
}

// The notifications and the focus question travel up the tree until a widget handles them
void TGUIWidget::NotifyDescendantRemoved(TGUIWidget* ancestor, TGUIWidget* descendant)
{
    if (m_pParent)
    {
        m_pParent->NotifyDescendantRemoved(ancestor, descendant);
    }
}

void TGUIWidget::NotifyDescendantRemoval(TGUIWidget* descendant)
{
    if (m_pParent)
    {
        m_pParent->NotifyDescendantRemoval(descendant);
    }
}

void TGUIWidget::NotifyDescendantAddition(TGUIWidget* descendant)
{
    if (m_pParent)
    {
        m_pParent->NotifyDescendantAddition(descendant);
    }
}

TGUIWidget* TGUIWidget::AllowsFocus(TGUIWidget* from)
{
    if (m_pParent)
    {
        return m_pParent->AllowsFocus(from);
    }
    return 0;
}

void TGUIWidget::OrderPosition(int position)
{
    if (m_pParent)
    {
        m_pParent->OrderChildSetPosition(this, position);
    }
}

void TGUIWidget::OrderBackward()
{
    if (m_pParent)
    {
        m_pParent->OrderChildMovePosition(this, 1);
    }
}

void TGUIWidget::OrderForward()
{
    if (m_pParent)
    {
        m_pParent->OrderChildMovePosition(this, -1);
    }
}

void TGUIWidget::OrderToBack()
{
    if (m_pParent)
    {
        m_pParent->OrderChildSetPosition(this, 0);
    }
}

void TGUIWidget::OrderToFront()
{
    if (m_pParent)
    {
        m_pParent->OrderChildSetPosition(this, -1);
    }
}

bool TGUIWidget::Val_animsync_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_FLOAT);
}

PPropertyValue TGUIWidget::Get_animsync_property() const
{
    return PPropertyValue(m_fAnimSync);
}

void TGUIWidget::Set_animsync_property(const PPropertyValue& value)
{
    m_fAnimSync = value.GetFloat();
}

PPropertyValue TGUIWidget::Get_placemode_property() const
{
    return PPropertyValue(m_ePlaceMode);
}

void TGUIWidget::Set_placemode_property(const PPropertyValue& value)
{
    m_ePlaceMode = (PlaceMode)value.GetInteger();
}

PPropertyValue TGUIWidget::Get_sizemode_vert_property() const
{
    return PPropertyValue(m_eSizeModeVert);
}

void TGUIWidget::Set_sizemode_vert_property(const PPropertyValue& value)
{
    m_eSizeModeVert = (SizeMode)value.GetInteger();
}

PPropertyValue TGUIWidget::Get_sizemode_horiz_property() const
{
    return PPropertyValue(m_eSizeModeHoriz);
}

void TGUIWidget::Set_sizemode_horiz_property(const PPropertyValue& value)
{
    m_eSizeModeHoriz = (SizeMode)value.GetInteger();
}

PPropertyValue TGUIWidget::Get_height_property() const
{
    return PPropertyValue(m_sHeight);
}

PPropertyValue TGUIWidget::Get_width_property() const
{
    return PPropertyValue(m_sWidth);
}

PPropertyValue TGUIWidget::Get_ypos_property() const
{
    return PPropertyValue(m_sY);
}

void TGUIWidget::Set_ypos_property(const PPropertyValue& value)
{
    m_sY = value.GetInteger();
}

PPropertyValue TGUIWidget::Get_xpos_property() const
{
    return PPropertyValue(m_sX);
}

void TGUIWidget::Set_xpos_property(const PPropertyValue& value)
{
    m_sX = value.GetInteger();
}

bool TGUIWidget::Val_sizemode_horiz_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT)
        && (value.GetInteger() == 0 || value.GetInteger() == 1 || value.GetInteger() == 2);
}

bool TGUIWidget::Val_sizemode_vert_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT)
        && (value.GetInteger() == 0 || value.GetInteger() == 1 || value.GetInteger() == 2);
}

bool TGUIWidget::Val_placemode_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && (value.GetInteger() == 0 || value.GetInteger() == 1);
}

bool TGUIWidget::Val_xpos_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && value.GetInteger() >= 0;
}

bool TGUIWidget::Val_ypos_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && value.GetInteger() >= 0;
}

// The widget has to end inside its parent
bool TGUIWidget::Val_width_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && (m_pParent == 0
        || m_sX + value.GetInteger() < m_pParent->GetWidth());
}

bool TGUIWidget::Val_height_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && (m_pParent == 0
        || m_sY + value.GetInteger() < m_pParent->GetHeight());
}

void TGUIWidget::Set_height_property(const PPropertyValue& value)
{
    if (m_sHeight != value.GetInteger()) {
        m_bValidated = false;
    }
    m_sHeight = value.GetInteger();
}

void TGUIWidget::Set_width_property(const PPropertyValue& value)
{
    if (m_sWidth != value.GetInteger()) {
        m_bValidated = false;
    }
    m_sWidth = value.GetInteger();
}

bool TGUIWidget::Val_name_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_TPCSTRING);
}

PPropertyValue TGUIWidget::Get_name_property() const
{
    return PPropertyValue(m_oName);
}

void TGUIWidget::Set_name_property(const PPropertyValue& value)
{
    m_oName = value.GetTPCString();
}

TClass TGUIWidget::m_sClass("TGUIWidget", &TGUIDeserialisable::m_sClass, TGUIWidget::CreateObject,
                            TGUIWidget::CreateObjectInPlace, TGUIWidget::InitialiseStatic,
                            TGUIWidget::DeinitialiseStatic, 0x10000);

TClass& TGUIWidget::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIWidget::DeinitialiseStatic()
{
    delete ms_widget_info;
    for (TArray<TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
    if (ms_paDirectionName != 0) {
        delete[] ms_paDirectionName;
    }
}

const char* const TGUIWidget::ms_paSizeModeNames[] = { "fixed", "preferred", "free" };
const char* const TGUIWidget::ms_paPlaceModeNames[] = { "fixed", "managed" };

// The names used when reading and writing widgets. InitialiseStatic sets each from the string of the same
// name; the binary exports none of them, so they are file statics (name: from that string).
static TPCString s_oWidgetName;         // "widget"
static TPCString s_oNameName;           // "name"
static TPCString s_oStyleName;          // "style"
static TPCString s_oTypeName;           // "type"
static TPCString s_oLayoutName;         // "layout"
static TPCString s_oWidthName;          // "width"
static TPCString s_oHeightName;         // "height"
static TPCString s_oXPosName;           // "xpos"
static TPCString s_oYPosName;           // "ypos"
static TPCString s_oStateName;          // "state"
static TPCString s_oAnimSyncName;       // "animsync"

// The widget's own properties, its five state variables and its widget class, then the names used when
// reading and writing widgets
void __stdcall TGUIWidget::InitialiseStatic()
{
    ms_oPropertySet = new TArray<TGUIPropertySpec*>(4, 0);
    ms_oPropertySetOrdered = new TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>;

    int sortHint = 0;
    TGUIPropertySpec* spec;

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("name"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWidget::Set_name_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWidget::Get_name_property),
        PPropertyValue::TYPE_TPCSTRING, false, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("sizemode_horiz"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWidget::Set_sizemode_horiz_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWidget::Get_sizemode_horiz_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 3, ms_paSizeModeNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("sizemode_vert"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWidget::Set_sizemode_vert_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWidget::Get_sizemode_vert_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 3, ms_paSizeModeNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("placemode"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWidget::Set_placemode_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWidget::Get_placemode_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 2, ms_paPlaceModeNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("xpos"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWidget::Set_xpos_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWidget::Get_xpos_property),
        PPropertyValue::TYPE_INT, false, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("ypos"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWidget::Set_ypos_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWidget::Get_ypos_property),
        PPropertyValue::TYPE_INT, false, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("width"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWidget::Set_width_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWidget::Get_width_property),
        PPropertyValue::TYPE_INT, false, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("height"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWidget::Set_height_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWidget::Get_height_property),
        PPropertyValue::TYPE_INT, false, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new TGUIPropertySpecSimple(TSystem::GetCStringPool()->Get("animsync"),
        static_cast<TGUIPropertySpecSimple::Setter>(&TGUIWidget::Set_animsync_property),
        static_cast<TGUIPropertySpecSimple::Getter>(&TGUIWidget::Get_animsync_property),
        PPropertyValue::TYPE_FLOAT, false, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    ms_widget_info->GetStateVarSet().Add(TGUIStateVarInfo(TSystem::GetCStringPool()->Get("Enabled"), 1));
    ms_widget_info->GetStateVarSet().Add(TGUIStateVarInfo(TSystem::GetCStringPool()->Get("Visible"), 4));
    ms_widget_info->GetStateVarSet().Add(TGUIStateVarInfo(TSystem::GetCStringPool()->Get("Focused"), 2));
    ms_widget_info->GetStateVarSet().Add(TGUIStateVarInfo(TSystem::GetCStringPool()->Get("Rollover"), 8));
    ms_widget_info->GetStateVarSet().Add(TGUIStateVarInfo(TSystem::GetCStringPool()->Get("Selected"), 0x10));

    ms_widget_info->SetWidgetName(TSystem::GetCStringPool()->Get("TGUIWidget"));
    ms_widget_info->SetWidgetLabel(TSystem::GetCStringPool()->Get("Widget"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->SetConcrete(false);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    TGUIInterface::AddWidgetClass(*ms_widget_info);

    TCStringPool* pool = TSystem::GetCStringPool();
    s_oWidgetName = pool->Get("widget");
    s_oNameName = pool->Get("name");
    s_oStyleName = pool->Get("style");
    s_oTypeName = pool->Get("type");
    s_oLayoutName = pool->Get("layout");
    s_oWidthName = pool->Get("width");
    s_oHeightName = pool->Get("height");
    s_oXPosName = pool->Get("xpos");
    s_oYPosName = pool->Get("ypos");
    s_oStateName = pool->Get("state");
    s_oAnimSyncName = pool->Get("animsync");
}

// The size is written only where it is fixed, and the position only where no layout manager of the parent sets it
bool TGUIWidget::Serialise(PProperties* properties)
{
    TSystem::GetCStringPool();
    TGUIDeserialisable::Serialise(properties);
    properties->PutProperty(s_oNameName, PPropertyValue(m_oName));
    if (m_eSizeModeHoriz == 0) {
        properties->PutProperty(s_oWidthName, PPropertyValue(static_cast<int>(m_sWidth)));
    }
    if (m_eSizeModeVert == 0) {
        properties->PutProperty(s_oHeightName, PPropertyValue(static_cast<int>(m_sHeight)));
    }
    if (m_ePlaceMode == PLACE_MODE_0 || m_pParent == 0 || m_pParent->m_pLayoutManager == 0) {
        properties->PutProperty(s_oXPosName, PPropertyValue(static_cast<int>(m_sX)));
        properties->PutProperty(s_oYPosName, PPropertyValue(static_cast<int>(m_sY)));
    }
    if (m_fAnimSync != 0.0f) {
        properties->PutProperty(s_oAnimSyncName, PPropertyValue(m_fAnimSync));
    }
    if (m_pStyle != 0) {
        properties->PutProperty(s_oStyleName, PPropertyValue(m_pStyle->GetName()));
    }
    if (m_pLayoutManager != 0) {
        PProperties* layout = new PProperties;
        properties->PutProperty(s_oLayoutName, PPropertyValue(layout));
        m_pLayoutManager->Serialise(layout);
    }
    if (!SerialiseState(properties)) {
        return false;
    }
    if (!SerialiseParameters(properties)) {
        return false;
    }
    if (!SerialiseChildren(properties)) {
        return false;
    }
    return true;
}

bool TGUIWidget::Deserialise(const PProperties* properties)
{
    TGUIInterface* gui = GetInterface();
    TGUIStyle* style = 0;
    TPCString name;
    const PPropertyValue* value = GetOptionalProperty(properties, s_oWidthName, PPropertyValue::TYPE_INT);
    if (value != 0) {
        m_sWidth = value->GetInteger();
    }
    value = GetOptionalProperty(properties, s_oHeightName, PPropertyValue::TYPE_INT);
    if (value != 0) {
        m_sHeight = value->GetInteger();
    }
    value = GetOptionalProperty(properties, s_oXPosName, PPropertyValue::TYPE_INT);
    if (value != 0) {
        m_sX = value->GetInteger();
    }
    value = GetOptionalProperty(properties, s_oYPosName, PPropertyValue::TYPE_INT);
    if (value != 0) {
        m_sY = value->GetInteger();
    }
    value = GetOptionalProperty(properties, s_oAnimSyncName, PPropertyValue::TYPE_FLOAT);
    if (value != 0) {
        m_fAnimSync = value->GetFloat();
    }
    value = properties->GetProperty(s_oStyleName);
    if (value != 0) {
        if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
            GetInterface()->Error(TCString("TGUIWidget: Incorrect type of 'style' property"));
            return false;
        }
        style = gui->FindStyleInstance(value->GetTPCString());
    }
    value = properties->GetProperty(s_oNameName);
    if (value != 0) {
        if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
            GetInterface()->Error(TCString("TGUIWidget: Incorrect type of 'name' property"));
            return false;
        }
        name = value->GetTPCString();
    }
    if (!TGUIDeserialisable::Deserialise(properties)) {
        return false;
    }
    SetStyle(style);
    m_oName = name;
    if (!DeserialiseState(properties)) {
        return false;
    }
    if (!DeserialiseParameters(properties)) {
        return false;
    }
    if (!DeserialiseChildren(properties)) {
        return false;
    }
    value = properties->GetProperty(s_oLayoutName);
    if (value != 0) {
        if (!value->IsType(PPropertyValue::TYPE_PROPS)) {
            GetInterface()->Error(TCString("TGUIWidget: Incorrect type of 'layout' property"));
            return false;
        }
        m_pLayoutManager = static_cast<TGUILayoutManager*>(TGUIDeserialisable::Create(GetInterface(), value->GetProperties()));
        if (m_pLayoutManager == 0) {
            return false;
        }
        m_pLayoutManager->Deserialise(value->GetProperties());
    } else {
        m_pLayoutManager = 0;
    }
    return true;
}

// TGUIWidget is abstract (Clone is pure virtual), so its factory functions create nothing
TObject* __stdcall TGUIWidget::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUIWidget::CreateObject()
{
    return 0;
}

void TGUIWidget::Create(TGUIInterface* gui, TGUIStyle* style, const TPCString& name)
{
    m_pInterface = gui;
    SetStyle(style);
    m_oName = name;
}

// The widget class's own properties come first, then one per parameter of the style
int TGUIWidget::GetPropertyCount() const
{
    if (m_pStyle != 0) {
        return m_pWidgetInfo->GetPropertyCount() + m_pStyle->GetParameterCount();
    }
    return m_pWidgetInfo->GetPropertyCount();
}

// Index runs over the widget class's properties first, then over the parameters of the style
const TGUIPropertySpec* TGUIWidget::GetPropertyInfo(int index) const
{
    if (index < m_pWidgetInfo->GetPropertyCount()) {
        return m_pWidgetInfo->GetPropertyInfo(index);
    }
    return m_pStyle->GetParameterInfo(index - m_pWidgetInfo->GetPropertyCount())->m_pPropertySpec;
}

bool TGUIWidget::CanMove() const
{
    return m_ePlaceMode == PLACE_MODE_0
        || (m_ePlaceMode == PLACE_MODE_1 && (m_pParent == 0 || m_pParent->GetLayoutManager() == 0));
}

// The children are numbered from 0 in list order
TGUIWidget* TGUIWidget::FindIndexedChild(int index) const
{
    int position = 0;
    for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin(); it != m_oChildren.End(); ++it) {
        if (position++ == index) {
            return it.Get();
        }
    }
    return 0;
}

// The direction names are indexed by NeighbourDirection; six of them are stored
TGUIWidget::NeighbourDirection TGUIWidget::GetDirectionEnum(const TPCString& name)
{
    for (int i = 0; i < 6; i++) {
        if (name == ms_paDirectionName[i]) {
            return (NeighbourDirection)i;
        }
    }
    return NEIGHBOUR_DIRECTION_NONE;
}

// A depth-first search for the child with the given name
TGUIWidget* TGUIWidget::FindNamedChild(const TPCString& name) const
{
    TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
    TNodeList<TGUIWidget>::Iterator end = m_oChildren.End();
    for (; it != end; ++it) {
        if (it->m_oName == name) {
            return it.Get();
        }
        TGUIWidget* found = it->FindNamedChild(name);
        if (found != 0) {
            return found;
        }
    }
    return 0;
}

// The nearest ancestor (or this widget) that manages its children, or this widget when there is none
TGUIWidget* TGUIWidget::FindChildManager()
{
    for (TGUIWidget* widget = this; widget != 0; widget = widget->m_pParent) {
        if (widget->ManagesChildren()) {
            return widget;
        }
    }
    return this;
}

// A widget can take focus when it and all its ancestors are enabled and visible
bool TGUIWidget::CanFocus()
{
    for (TGUIWidget* widget = this; widget != 0; widget = widget->m_pParent) {
        if (!widget->IsEnabled() || !widget->IsVisible()) {
            return false;
        }
    }
    return true;
}

// The state variables of the widget class name the bits of m_uiState they control
void TGUIWidget::Set_state_property(const TPCString& name, bool set)
{
    const TGUIStateVarInfo* info = m_pWidgetInfo->GetStateVarInfo(name);
    if (info != 0) {
        if (set == true) {
            m_uiState |= info->m_uiStateBits;
        } else {
            m_uiState &= ~info->m_uiStateBits;
        }
    }
}

void TGUIWidget::Set_state_property(int index, bool set)
{
    const TGUIStateVarInfo* info = m_pWidgetInfo->GetStateVarInfo(index);
    if (set == true) {
        m_uiState |= info->m_uiStateBits;
    } else {
        m_uiState &= ~info->m_uiStateBits;
    }
}

bool TGUIWidget::Get_state_property(int index)
{
    return IsState(m_pWidgetInfo->GetStateVarInfo(index)->m_uiStateBits);
}

bool TGUIWidget::Get_state_property(const TPCString& name)
{
    const TGUIStateVarInfo* info = m_pWidgetInfo->GetStateVarInfo(name);
    if (info != 0) {
        return IsState(info->m_uiStateBits);
    }
    return false;
}

// A wide string parameter is stored as a temporary localised string
void TGUIWidget::SetParameter(int index, const TWString& value)
{
    m_pStyle->GetParameterInfo(index);
    m_pParameters[index].SetTLString(TSystem::GetLocale()->GetTemporary(value));
    InvalidateComponentCache(false);
}

void TGUIWidget::SetParameter(int index, const TLString& value)
{
    m_pStyle->GetParameterInfo(index);
    m_pParameters[index].SetTLString(value);
    InvalidateComponentCache(false);
}

void TGUIWidget::SetParameter(int index, TGUITextureSection* value)
{
    m_pStyle->GetParameterInfo(index);
    m_pParameters[index].SetTObject(value);
    InvalidateComponentCache(false);
}

// A parameter the style declares without a type is stored without rebuilding the components
void TGUIWidget::SetParameter(int index, const PPropertyValue& value)
{
    if (m_pStyle->GetParameterInfo(index)->m_pType != PPropertyValue::TYPE_UNDEF) {
        m_pParameters[index] = value;
        InvalidateComponentCache(false);
    } else {
        m_pParameters[index] = value;
    }
}

PPropertyValue TGUIWidget::GetParameter(int index) const
{
    m_pStyle->GetParameterInfo(index);
    return m_pParameters[index];
}

bool TGUIWidget::Val_style_parameter(const PPropertyValue& value, TGUIStyleParameterInfo* info)
{
    return true;
}

PPropertyValue TGUIWidget::Get_style_parameter(TGUIStyleParameterInfo* info) const
{
    int index = info->m_iIndex;
    m_pStyle->GetParameterInfo(index);
    return m_pParameters[index];
}

// Positions are relative to the parent, so the device position is the sum along the chain of parents
void TGUIWidget::TransformDeviceToWidget(int x, int y, int& widgetX, int& widgetY) const
{
    const TGUIWidget* widget = this;
    const TGUIWidget* parent;
    while ((parent = widget->m_pParent) != 0) {
        y -= widget->m_sY;
        x -= widget->m_sX;
        widget = parent;
    }
    widgetX = x - widget->m_sX;
    widgetY = y - widget->m_sY;
}

void TGUIWidget::TransformWidgetToDevice(int x, int y, int& deviceX, int& deviceY) const
{
    const TGUIWidget* widget = this;
    const TGUIWidget* parent;
    while ((parent = widget->m_pParent) != 0) {
        y += widget->m_sY;
        x += widget->m_sX;
        widget = parent;
    }
    deviceX = x + widget->m_sX;
    deviceY = y + widget->m_sY;
}

// The widget class's properties are searched first, then the parameters of the style
const TGUIPropertySpec* TGUIWidget::FindPropertyInfo(const TPCString& name) const
{
    const TGUIPropertySpec* info = TGUIDeserialisable::FindPropertyInfo(name);
    if (info != 0) {
        return info;
    }
    if (m_pStyle != 0) {
        const TGUIStyleParameterInfo* parameter = m_pStyle->GetParameterInfo(name);
        if (parameter != 0) {
            return parameter->m_pPropertySpec;
        }
    }
    return 0;
}

} // namespace Toshi

namespace Toshi {

unsigned int TGUIWidget::GetStateSlaveMask(TGUIWidget* slave)
{
    for (StateSlaveInfo* info = m_oStateSlaves.Begin(); info != m_oStateSlaves.End(); info = info->Next())
    {
        if (info->m_pSlave == slave)
        {
            return info->m_uiMask;
        }
    }
    return 0;
}

void TGUIWidget::SetInterface(TGUIInterface* gui)
{
    m_pInterface = gui;
    for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin(); it != m_oChildren.End(); ++it) {
        if (it->GetInterface() != gui) {
            it->SetInterface(gui);
        }
    }
}

void TGUIWidget::RemoveWidget(TGUIWidget* widget)
{
    NotifyDescendantRemoval(widget);
    TGUIWidget* parent = widget->m_pParent;
    m_oChildren.Remove(widget);
    widget->m_pParent = 0;
    widget->NotifyParentChange(0);
    NotifyDescendantRemoved(widget, parent);
}

// Calls enter for this widget and every widget below it before their children and leave after them; filter, if
// given, is called first and stops the walk when it does not return true. (Parameter names invented.)
void TGUIWidget::RecurseTree(bool (__stdcall* enter)(TGUIWidget*, void*), bool (__stdcall* leave)(TGUIWidget*, void*),
                             bool (__stdcall* filter)(TGUIWidget*, void*), void* data)
{
    if (filter == 0 || filter(this, data) == true) {
        if (enter != 0) {
            enter(this, data);
        }
        RecurseTree2(enter, leave, filter, data);
        if (leave != 0) {
            leave(this, data);
        }
    }
}

// Makes the slave follow the state bits of the mask, in addition to the ones it follows already
void TGUIWidget::AddStateSlave(TGUIWidget* slave, unsigned int mask)
{
    for (StateSlaveInfo* info = m_oStateSlaves.Begin(); info != m_oStateSlaves.End(); info = info->Next()) {
        if (info->m_pSlave == slave) {
            info->m_uiMask |= mask;
            return;
        }
    }
    m_oStateSlaves.InsertTail(new StateSlaveInfo(slave, mask));
}

void TGUIWidget::RemoveStateSlave(TGUIWidget* slave, unsigned int mask)
{
    for (StateSlaveInfo* info = m_oStateSlaves.Begin(); info != m_oStateSlaves.End(); info = info->Next()) {
        if (info->m_pSlave == slave) {
            info->m_uiMask &= ~mask;
            if (info->m_uiMask == 0) {
                info->Remove();
                delete info;
            }
            break;
        }
    }
}

bool TGUIWidget::OnPaint(TGUIDisplayContext* context)
{
    if (m_pStyle != 0) {
        m_pStyle->Paint(context, this, m_uiState, m_pParameters, m_pComponentCaches);
    }
    TGUIWidgetPaintEvent event;
    event.m_pContext = context;
    m_oPaintEmitter.Throw(event);
    return false;
}

// The topmost child at the point that has the state
TGUIWidget* TGUIWidget::GetChildAtPoint(int x, int y, unsigned int flags, unsigned int mask)
{
    for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Tail(); it != m_oChildren.End(); --it) {
        if (it->IsState(flags, mask)) {
            int localX = x - it->m_sX;
            int localY = y - it->m_sY;
            if (localX >= 0 && localX < it->m_sWidth && localY >= 0 && localY < it->m_sHeight) {
                return it.Get();
            }
        }
    }
    return 0;
}

// A widget that moves to another parent stops leading its state slaves
void TGUIWidget::NotifyParentChange(TGUIWidget* parent)
{
    while (!m_oStateSlaves.IsEmpty()) {
        StateSlaveInfo* info = m_oStateSlaves.Head();
        info->Remove();
        delete info;
    }
    if (parent != 0) {
        parent->NotifyDescendantAddition(this);
    }
}

void TGUIWidget::SetComponentBBox(int component, int x, int y, int width, int height)
{
    TGUIComponentCache& cache = m_pComponentCaches[component];
    if (cache.m_oBBox.m_iWidth != width || cache.m_oBBox.m_iHeight != height) {
        cache.Invalidate();
    }
    cache.m_oBBox.m_iX = x;
    cache.m_oBBox.m_iY = y;
    cache.m_oBBox.m_iWidth = width;
    cache.m_oBBox.m_iHeight = height;
}

void TGUIWidget::GetComponentBBox(int component, int& x, int& y, int& width, int& height)
{
    const TGUIRectangle& bbox = m_pComponentCaches[component].m_oBBox;
    x = bbox.m_iX;
    y = bbox.m_iY;
    width = bbox.m_iWidth;
    height = bbox.m_iHeight;
}

// The layout manager packs the children, or each child packs itself
void TGUIWidget::PackChildren()
{
    if (m_pLayoutManager != 0) {
        m_pLayoutManager->DoPack(this);
    } else {
        for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin(); it != m_oChildren.End(); ++it) {
            it->Pack();
        }
    }
}

bool TGUIWidget::SerialiseChildren(PProperties* properties)
{
    TSystem::GetCStringPool();
    for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin(); it != m_oChildren.End(); ++it) {
        PProperties* childProperties = new PProperties;
        properties->PutProperty(s_oWidgetName, PPropertyValue(childProperties));
        it->Serialise(childProperties);
    }
    return true;
}

// The layout manager decides the size of a widget with children; without one it is empty
void TGUIWidget::LayoutChildren(short width, short height)
{
    for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin(); it != m_oChildren.End(); ++it) {
        it->Layout(width, height);
        if (!it->IsLayoutValid() && (m_eSizeModeHoriz != 0 || m_eSizeModeVert != 0)) {
            m_bLayoutValid = false;
        }
    }
    if (m_eSizeModeHoriz != 0 || m_eSizeModeVert != 0) {
        if (m_pLayoutManager != 0) {
            int layoutWidth = 0;
            int layoutHeight = 0;
            m_pLayoutManager->DoLayout(this, layoutWidth, layoutHeight);
            if (m_eSizeModeHoriz != 0) {
                SetWidth(layoutWidth);
            }
            if (m_eSizeModeVert != 0) {
                SetHeight(layoutHeight);
            }
        } else {
            if (m_eSizeModeHoriz != 0) {
                SetWidth(0);
            }
            if (m_eSizeModeVert != 0) {
                SetHeight(0);
            }
        }
    }
}

// Creates the widgets of the "widget" properties. One with a style gets the type of the style's widgets.
bool TGUIWidget::DeserialiseChildren(const PProperties* properties)
{
    TSystem::GetCStringPool();
    TQList<PProperties::PProperty>::Iterator it = properties->Begin();
    const PProperties::PProperty* property = properties->FindProperty(s_oWidgetName, it);
    while (property != 0) {
        if (!property->GetValue()->IsType(PPropertyValue::TYPE_PROPS)) {
            GetInterface()->Error(TCString().Format("TGUIWidget: Incorrect type of 'widget' property"));
            return false;
        }
        const PProperties* widgetProperties = property->GetValue()->GetProperties();
        const PPropertyValue* styleName = widgetProperties->GetProperty(s_oStyleName);
        if (styleName != 0) {
            TGUIStyle* style = GetInterface()->FindStyleInstance(styleName->GetTPCString());
            if (style == 0) {
                GetInterface()->Error(TCString().Format("TGUIWidget: Unknown widget style '%s'", styleName->GetTPCString()->GetString(0)));
                return false;
            }
            const_cast<PPropertyValue*>(widgetProperties->GetProperty(s_oTypeName))->SetTPCString(style->GetWidgetInfo()->GetWidgetName());
        }
        TGUIWidget* widget = static_cast<TGUIWidget*>(TGUIDeserialisable::Create(GetInterface(), widgetProperties));
        if (widget == 0) {
            return false;
        }
        widget->Deserialise(widgetProperties);
        AddWidgetPrivate(widget);
        widget->SetFocused(false);
        property = properties->FindProperty(s_oWidgetName, it);
    }
    return true;
}

} // namespace Toshi
