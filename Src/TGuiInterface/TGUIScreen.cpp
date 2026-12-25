// TGUIScreen accessors and the input manager stack. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIScreen.h"
#include "TGUIInterface.h"
#include "TGUIInputContext.h"
#include "TGUIAudioContext.h"
#include "TGUIWidgetInfo.h"
#include "TGUIStateVarInfo.h"
#include "TSystem.h"

namespace Toshi {

TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* TGUIScreen::ms_oPropertySetOrdered;
TArray<TGUIPropertySpec*>* TGUIScreen::ms_oPropertySet;
TGUIWidgetInfo* TGUIScreen::ms_widget_info;

bool TGUIScreen::Deserialise(const PProperties* properties)
{
    return false;
}

bool TGUIScreen::Serialise(PProperties* properties)
{
    return false;
}

TGUIWidget* TGUIScreen::AllowsFocus(TGUIWidget* from)
{
    return from;
}

void TGUIScreen::SetPointerSpeed(float speed)
{
    m_fPointerSpeed = speed;
}

bool TGUIScreen::IsPointerVisible() const
{
    return m_bPointerVisible;
}

void TGUIScreen::SetAudioContext(TGUIAudioContext* context)
{
    m_pAudioContext = context;
}

void TGUIScreen::SetDisplayContext(TGUIDisplayContext* context)
{
    m_pDisplayContext = context;
}

void TGUIScreen::PushInputManager(TGUIInputManager* manager)
{
    m_iInputManagerIndex++;
    if (m_iInputManagerIndex < 8) {
        m_apInputManagers[m_iInputManagerIndex] = manager;
    }
}

TGUIWidget* TGUIScreen::GetFocusGrabWidget() const
{
    int top = m_oFocusGrabWidgets.m_count - 1;
    return m_oFocusGrabWidgets.m_data[top];
}

bool TGUIScreen::IsPaintContinued()
{
    return m_unk134 != 0;
}

void TGUIScreen::NotifyDescendantCanFocus(TGUIWidget* widget)
{
}

void TGUIScreen::NotifyFocusGained()
{
}

void TGUIScreen::NotifyFocusLost()
{
}

void TGUIScreen::GrabPointer(TGUIWidget* widget)
{
    m_pPointerGrabWidget = widget;
}

void TGUIScreen::Pack()
{
    PackChildren();
}

void TGUIScreen::Layout(short width, short height)
{
    SetLayoutValid(true);
}

void __stdcall TGUIScreen::pointer_in_callback(TGUIWidget* widget)
{
    widget->OnPointerEnter();
}

void __stdcall TGUIScreen::pointer_out_callback(TGUIWidget* widget)
{
    widget->OnPointerExit();
}

const TArray<TGUIPropertySpec*>* TGUIScreen::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* TGUIScreen::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void TGUIScreen::ContinuePaint()
{
    if (m_unk134) {
        Paint(m_unk134);
    }
}

void TGUIScreen::RestartPaint()
{
    Paint(0);
}

void TGUIScreen::SetPointerAccel(int accel, int unused, int limit)
{
    m_unk138 = accel;
    m_unk13C = accel;
    m_unk140 = limit;
}

void TGUIScreen::SetPointerImage(TGUITextureSection* image, int hotspotX, int hotspotY)
{
    m_pPointerImage = image;
    m_unk128 = hotspotX;
    m_unk12C = hotspotY;
}

// The context knows the screen it belongs to: detach the old context, attach the new one
void TGUIScreen::SetInputContext(TGUIInputContext* context)
{
    if (m_pInputContext)
        m_pInputContext->SetScreen(0);
    m_pInputContext = context;
    if (context)
        context->SetScreen(this);
}

// Releases of the buttons in bits 9-12 of the doodad are consumed by the screen itself
bool TGUIScreen::OnButtonRelease(TInputInterface::InputEvent* event, int doodad)
{
    if (doodad & 0x1E00)
        return true;
    return TGUIWidget::OnButtonRelease(event, doodad);
}

TClass TGUIScreen::m_sClass("TGUIScreen", &TGUIWidget::m_sClass, TGUIScreen::CreateObject, TGUIScreen::CreateObjectInPlace,
                            TGUIScreen::InitialiseStatic, TGUIScreen::DeinitialiseStatic, 0x10000);

// Copies the properties of the base widget and registers the widget class with the GUI
void __stdcall TGUIScreen::InitialiseStatic()
{
    ms_oPropertySet = new TArray<TGUIPropertySpec*>;
    ms_oPropertySetOrdered = new TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>;
    for (TArray<TGUIPropertySpec*>::Iterator it = TGUIWidget::ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        TGUIPropertySpec* property = (*it)->Clone();
        ms_oPropertySet->Add(property);
        ms_oPropertySetOrdered->Add(property);
    }
    ms_widget_info->SetWidgetName(TSystem::GetCStringPool()->Get("TGUIScreen"));
    ms_widget_info->SetWidgetLabel(TSystem::GetCStringPool()->Get("Screen"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(false);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    TGUIInterface::AddWidgetClass(*ms_widget_info);
}

void __stdcall TGUIScreen::DeinitialiseStatic()
{
    delete ms_widget_info;
    for (TArray<TGUIPropertySpec*>::Iterator it = ms_oPropertySet->Begin(); it.IsValid(); ++it) {
        delete *it;
    }
    delete ms_oPropertySet;
    delete ms_oPropertySetOrdered;
    ms_oPropertySet = 0;
    ms_oPropertySetOrdered = 0;
}

TObject* __stdcall TGUIScreen::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUIScreen::CreateObject()
{
    return 0;
}

TClass& TGUIScreen::GetClass() const
{
    return m_sClass;
}

// name: TGUIScreen::TGUIScreen (exported)
// The screen starts with one empty focus grab slot and is its own first input manager.
TGUIScreen::TGUIScreen()
    : m_oFocusChangeEmitter(this), m_oRolloverEmitter(this), m_oPaintEmitter(this), m_pDisplayContext(0),
      m_pAudioContext(0), m_pInputContext(0), m_iInputManagerIndex(0), m_pFocusedWindow(0), m_pFocusedWidget(0),
      m_pPointerGrabWidget(0), m_oFocusGrabWidgets(4, 4), m_pWidgetUnderPointer(this), m_unk110(true), m_unk111(true),
      m_iPointerX(0), m_iPointerY(0), m_fPointerSpeed(1.0f), m_pPointerImage(0), m_bPointerVisible(false),
      m_unk134(0), m_unk138(6), m_unk13C(10), m_unk140(1)
{
    m_oFocusGrabWidgets.Add(0);
    m_apInputManagers[m_iInputManagerIndex] = this;
    m_pWidgetInfo = ms_widget_info;
    SetEnabled(true);
    SetVisible(true);
}

// Only the interface may delete its screens.
TGUIScreen::~TGUIScreen()
{
    if (m_pInterface)
        m_pInterface->Error(TCString("Attempt to delete a TGUIScreen by entity other than TGUIInterface!"));
    RemoveAllWidgets();
}

void TGUIScreen::InvalidateWidgetUnderPointer()
{
    if (m_unk111)
    {
        GetInputManager()->DoRolloverUpdate();
    }
}

void TGUIScreen::AllowRolloverUpdate(bool allow)
{
    if (allow != m_unk111)
    {
        m_unk111 = allow;
        if (allow == true)
        {
            GetInputManager()->DoRolloverUpdate();
        }
    }
}

bool TGUIScreen::DoPointerMove(TInputInterface::InputEvent* event, int doodad)
{
    if (UpdatePointerPosition(event, doodad))
    {
        return true;
    }
    return false;
}

TGUIScreen* TGUIScreen::Clone() const
{
    return new TGUIScreen(*this);
}

// The focused widget gets the event first, then its parents until one of them uses it
bool TGUIScreen::DoButtonRepeat(TInputInterface::InputEvent* event, int doodad)
{
    for (TGUIWidget* widget = m_pFocusedWidget; widget != 0; widget = widget->GetParentWidget()) {
        if (widget->OnButtonRepeat(event, doodad) == true) {
            return true;
        }
    }
    return false;
}

bool TGUIScreen::DoButtonRelease(TInputInterface::InputEvent* event, int doodad)
{
    for (TGUIWidget* widget = m_pFocusedWidget; widget != 0; widget = widget->GetParentWidget()) {
        if (widget->OnButtonRelease(event, doodad) == true) {
            return true;
        }
    }
    return false;
}

bool TGUIScreen::DoAxisMove(TInputInterface::InputEvent* event, int doodad)
{
    for (TGUIWidget* widget = m_pFocusedWidget; widget != 0; widget = widget->GetParentWidget()) {
        if (widget->OnAxisMove(event, doodad) == true) {
            return true;
        }
    }
    return false;
}

void TGUIScreen::DoRolloverUpdate()
{
    int localX = 0;
    int localY = 0;
    TGUIWidget* widget = HitTestDeepest(m_iPointerX, m_iPointerY, localX, localY, STATE_ENABLED | STATE_VISIBLE, STATE_ENABLED | STATE_VISIBLE);
    RefreshPointerPosition(widget, localX, localY);
}

// CanFocus tells the screen about a widget that can have the focus; its answer is not used here
void TGUIScreen::NotifyDescendantAddition(TGUIWidget* descendant)
{
    if (m_pPointerGrabWidget == 0) {
        descendant->CanFocus();
    }
    TGUIWidget::NotifyDescendantAddition(descendant);
}

bool TGUIScreen::MoveFocus(NeighbourDirection direction)
{
    if (m_pFocusedWidget == 0 || m_pFocusedWidget == this) {
        return false;
    }
    TGUIWidget* widget = m_pFocusedWindow->FindFocusNeighbour(m_pFocusedWidget, direction);
    if (widget == 0 || widget == m_pFocusedWidget) {
        return false;
    }
    m_pAudioContext->PlaySound(m_unk120);
    ChangeWidgetFocus(widget, true);
    return true;
}

void TGUIScreen::ReleasePointer(TGUIWidget* widget)
{
    if (m_pPointerGrabWidget != widget) {
        return;
    }
    TGUIWidget* parent = m_pPointerGrabWidget->GetParentWidget();
    WalkUpDownTree(parent, GetWidgetUnderPointer(), pointer_out_callback, pointer_in_callback);
    m_pPointerGrabWidget = 0;
}

void TGUIScreen::ReleaseFocus(TGUIWidget* widget)
{
    for (int i = m_oFocusGrabWidgets.Count() - 1; i >= 0; i--) {
        if (m_oFocusGrabWidgets[i] == widget) {
            m_oFocusGrabWidgets.Remove(i);
            return;
        }
    }
}

} // namespace Toshi
