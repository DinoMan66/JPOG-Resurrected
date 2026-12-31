// PGUISliderBar accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "TGUIPropertySpecSimple.h"
#include "PGUISliderBar.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"
#include "TGUIValueChangeEvent.h"
#include "TGUIComponentCache.h"
#include "TSystem.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TGUIInterface.h"
#include "TGUIAudioContext.h"
#include "PPropertyName.h"
#include "TGUIStateVarInfo.h"
#include "TGUIStyle.h"
#include "TGUIStyleRootComponent.h"

static inline const int& Min(const int& a, const int& b)
{
    return (b < a) ? b : a;
}

static inline const int& Max(const int& a, const int& b)
{
    return (a < b) ? b : a;
}

static inline const float& Min(const float& a, const float& b)
{
    return (b < a) ? b : a;
}

static inline const float& Max(const float& a, const float& b)
{
    return (a < b) ? b : a;
}

Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUISliderBar::ms_oPropertySetOrdered;
Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUISliderBar::ms_oPropertySet;

Toshi::TGUIWidgetInfo* PGUISliderBar::ms_widget_info;

PGUISliderBar::~PGUISliderBar()
{
}

const Toshi::TGUIWidgetInfo* PGUISliderBar::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

bool PGUISliderBar::AcceptsFocus() const
{
    return true;
}

float PGUISliderBar::GetStepValue() const
{
    return m_fStepValue;
}

float PGUISliderBar::GetMaximumValue() const
{
    return m_fMaximumValue;
}

float PGUISliderBar::GetMinimumValue() const
{
    return m_fMinimumValue;
}

float PGUISliderBar::GetCurrentValue() const
{
    return m_fCurrentValue;
}

bool PGUISliderBar::IsCanIncrement() const
{
    return IsState(STATE_CAN_INCREMENT);
}

bool PGUISliderBar::IsCanDecrement() const
{
    return IsState(STATE_CAN_DECREMENT);
}

bool PGUISliderBar::IsIncrementing() const
{
    return IsState(STATE_INCREMENTING);
}

bool PGUISliderBar::IsDragging() const
{
    return IsState(STATE_DRAGGING);
}

void PGUISliderBar::SetOrientation(int orientation)
{
    if (orientation == 0 || orientation == 1)
    {
        m_iOrientation = orientation;
    }
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* PGUISliderBar::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* PGUISliderBar::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

bool PGUISliderBar::IsDecrementing() const
{
    return IsState(STATE_DECREMENTING);
}

void PGUISliderBar::SetCanIncrement(bool value)
{
    SetState(STATE_CAN_INCREMENT, value);
}

void PGUISliderBar::SetCanDecrement(bool value)
{
    SetState(STATE_CAN_DECREMENT, value);
}

void PGUISliderBar::SetDecrementing(bool value)
{
    SetState(STATE_DECREMENTING, value);
}

void PGUISliderBar::SetIncrementing(bool value)
{
    SetState(STATE_INCREMENTING, value);
}

void PGUISliderBar::SetDragging(bool value)
{
    SetState(STATE_DRAGGING, value);
}

inline void PGUISliderBar::SetMaximumValue(float value)
{
    m_fMaximumValue = Max(value, m_fMinimumValue);
    m_fCurrentValue = Min(m_fCurrentValue, m_fMaximumValue);
    UpdateKnob();
}

inline void PGUISliderBar::SetMinimumValue(float value)
{
    m_fMinimumValue = Min(value, m_fMaximumValue);
    m_fCurrentValue = Max(m_fCurrentValue, m_fMinimumValue);
    UpdateKnob();
}

inline void PGUISliderBar::SetCurrentValue(float value)
{
    m_fCurrentValue = Max(m_fMinimumValue, Min(m_fMaximumValue, value));
    UpdateKnob();
}

void PGUISliderBar::SetRange(float minimum, float maximum)
{
    m_fMinimumValue = minimum;
    m_fMaximumValue = Max(minimum, maximum);
    m_fCurrentValue = Max(m_fMinimumValue, Min(m_fMaximumValue, m_fCurrentValue));
    UpdateKnob();
}

void PGUISliderBar::SetStepValue(float value)
{
    m_fStepValue = Max(0.0f, value);
}

PPropertyValue PGUISliderBar::Get_orientation_property() const
{
    return PPropertyValue(m_iOrientation);
}

bool PGUISliderBar::Val_valuestep_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_FLOAT);
}

PPropertyValue PGUISliderBar::Get_valuestep_property() const
{
    return PPropertyValue(m_fStepValue);
}

void PGUISliderBar::Set_valuestep_property(const PPropertyValue& value)
{
    SetStepValue(value.GetFloat());
}

bool PGUISliderBar::Val_valuecurr_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_FLOAT);
}

PPropertyValue PGUISliderBar::Get_valuecurr_property() const
{
    return PPropertyValue(m_fCurrentValue);
}

void PGUISliderBar::Set_valuecurr_property(const PPropertyValue& value)
{
    SetCurrentValue(value.GetFloat());
    Pack();
}

bool PGUISliderBar::Val_valuemax_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_FLOAT);
}

PPropertyValue PGUISliderBar::Get_valuemax_property() const
{
    return PPropertyValue(m_fMaximumValue);
}

void PGUISliderBar::Set_valuemax_property(const PPropertyValue& value)
{
    SetMaximumValue(value.GetFloat());
    Pack();
}

bool PGUISliderBar::Val_valuemin_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_FLOAT);
}

PPropertyValue PGUISliderBar::Get_valuemin_property() const
{
    return PPropertyValue(m_fMinimumValue);
}

void PGUISliderBar::Set_valuemin_property(const PPropertyValue& value)
{
    SetMinimumValue(value.GetFloat());
    Pack();
}

bool PGUISliderBar::Serialise(PProperties* properties)
{
    if (!TGUIWidget::Serialise(properties)) {
        return false;
    }
    return true;
}

bool PGUISliderBar::Deserialise(const PProperties* properties)
{
    if (!TGUIWidget::Deserialise(properties)) {
        return false;
    }
    return true;
}

void PGUISliderBar::Pack()
{
    PackComponents();
}

bool PGUISliderBar::Val_orientation_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && (value.GetInteger() == 0 || value.GetInteger() == 1);
}

void PGUISliderBar::NotifyFocusLost(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to)
{
    SetIncrementing(false);
    SetDecrementing(false);
    SetDragging(false);
    TGUIWidget::NotifyFocusLost(from, to);
}

PGUISliderBar* PGUISliderBar::Clone() const
{
    return new PGUISliderBar(*this);
}

Toshi::TClass PGUISliderBar::m_sClass("PGUISliderBar", &Toshi::TGUIWidget::m_sClass, PGUISliderBar::CreateObject, PGUISliderBar::CreateObjectInPlace,
                                      PGUISliderBar::InitialiseStatic, PGUISliderBar::DeinitialiseStatic, 0x10000);

Toshi::TObject* __stdcall PGUISliderBar::CreateObjectInPlace(void* memory)
{
    return new (memory) PGUISliderBar;
}

Toshi::TObject* __stdcall PGUISliderBar::CreateObject()
{
    return new PGUISliderBar;
}

Toshi::TClass& PGUISliderBar::GetClass() const
{
    return m_sClass;
}

// Copies the base class's properties and adds its own, then registers the class with the GUI
void __stdcall PGUISliderBar::InitialiseStatic()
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
    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("valuemin"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUISliderBar::Set_valuemin_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUISliderBar::Get_valuemin_property),
        PPropertyValue::TYPE_FLOAT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("valuemax"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUISliderBar::Set_valuemax_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUISliderBar::Get_valuemax_property),
        PPropertyValue::TYPE_FLOAT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("valuecurr"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUISliderBar::Set_valuecurr_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUISliderBar::Get_valuecurr_property),
        PPropertyValue::TYPE_FLOAT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("valuestep"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUISliderBar::Set_valuestep_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUISliderBar::Get_valuestep_property),
        PPropertyValue::TYPE_FLOAT, true, &m_sClass, sortHint++);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    spec = new Toshi::TGUIPropertySpecSimple(Toshi::TSystem::GetCStringPool()->Get("orientation"),
        static_cast<Toshi::TGUIPropertySpecSimple::Setter>(&PGUISliderBar::Set_orientation_property),
        static_cast<Toshi::TGUIPropertySpecSimple::Getter>(&PGUISliderBar::Get_orientation_property),
        PPropertyValue::TYPE_INT, true, &m_sClass, sortHint++, 2, ms_paOrientationNames);
    ms_oPropertySet->Add(spec);
    ms_oPropertySetOrdered->Add(spec);

    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("Dragging"), STATE_DRAGGING));
    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("Incrementing"), STATE_INCREMENTING));
    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("Decrementing"), STATE_DECREMENTING));
    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("CanIncrement"), STATE_CAN_INCREMENT));
    ms_widget_info->GetStateVarSet().Add(Toshi::TGUIStateVarInfo(Toshi::TSystem::GetCStringPool()->Get("CanDecrement"), STATE_CAN_DECREMENT));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("background"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("track"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("pretrack"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("posttrack"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("preicon"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("posticon"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("knob"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("knoblabel"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("tracklabel"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("prelabel"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("postlabel"));
    ms_widget_info->GetComponentNameSet().Add(Toshi::TSystem::GetCStringPool()->Get("foreground"));
    ms_widget_info->SetWidgetName(Toshi::TSystem::GetCStringPool()->Get("PGUISliderBar"));
    ms_widget_info->SetWidgetLabel(Toshi::TSystem::GetCStringPool()->Get("Slider Bar"));
    ms_widget_info->SetProperties(ms_oPropertySetOrdered);
    ms_widget_info->AddStateVars(Toshi::TGUIWidget::ms_widget_info->GetStateVarSet());
    ms_widget_info->SetConcrete(true);
    ms_widget_info->GetComponentNameSet().SetCapacity(ms_widget_info->GetComponentCount());
    Toshi::TGUIInterface::AddWidgetClass(*ms_widget_info);
}

// Frees the widget info and the property specs that InitialiseStatic made
void __stdcall PGUISliderBar::DeinitialiseStatic()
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

PGUISliderBar::PGUISliderBar(const PGUISliderBar& other)
    : TGUIWidget(other), m_oValueChangeEmitter(this), m_unk98(0), m_unk9C(0), m_fMinimumValue(other.m_fMinimumValue),
      m_fMaximumValue(other.m_fMaximumValue), m_fCurrentValue(other.m_fCurrentValue), m_fStepValue(other.m_fStepValue),
      m_iOrientation(other.m_iOrientation)
{
}

// Tells the listeners the current value
void PGUISliderBar::ThrowValueChange()
{
    PPropertyValue value(m_fCurrentValue);
    Toshi::TGUIValueChangeEvent event(value);
    m_oValueChangeEmitter.Throw(event);
}

// Only the directions whose size follows the content are laid out
void PGUISliderBar::Layout(short width, short height)
{
    SetLayoutValid(true);
    if (GetSizeModeHoriz() == 0 && GetSizeModeVert() == 0) {
        return;
    }
    int layoutWidth = 0;
    int layoutHeight = 0;
    LayoutComponents(layoutWidth, layoutHeight);
    if (GetSizeModeHoriz() != 0) {
        SetWidth(layoutWidth);
    }
    if (GetSizeModeVert() != 0) {
        SetHeight(layoutHeight);
    }
}

// Drags the knob: its middle follows the pointer inside part 1
bool PGUISliderBar::OnPointerMove(int x, int y)
{
    if (IsState(STATE_DRAGGING)) {
        switch (m_iOrientation) {
        case 0:
            {
                int position = x - m_unk98 - (GetComponentBBox(1).m_iX + GetComponentBBox(6).m_iWidth / 2);
                position = Max(position, 0);
                int range = GetComponentBBox(1).m_iWidth - GetComponentBBox(6).m_iWidth;
                position = Min(position, range);
                m_fCurrentValue = m_fMinimumValue + static_cast<float>(position) / static_cast<float>(range) * (m_fMaximumValue - m_fMinimumValue);
            }
            break;
        case 1:
            {
                int position = y - m_unk9C - (GetComponentBBox(1).m_iY + GetComponentBBox(6).m_iHeight / 2);
                position = Max(position, 0);
                int range = GetComponentBBox(1).m_iHeight - GetComponentBBox(6).m_iHeight;
                position = Min(position, range);
                m_fCurrentValue = m_fMaximumValue - static_cast<float>(position) / static_cast<float>(range) * (m_fMaximumValue - m_fMinimumValue);
            }
            break;
        }
        UpdateKnob();
        ThrowValueChange();
    }
    return true;
}

// The cursor keys and the arrows move the value by one step, a click on the track sets it
bool PGUISliderBar::OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonPress(event, doodad) == true) {
        return true;
    }
    if ((((doodad & 0x200) && m_iOrientation == 1) || ((doodad & 0x400) && m_iOrientation == 0)) && !IsState(STATE_DECREMENTING)) {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        if (m_fCurrentValue < m_fMaximumValue) {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"increment")))));
        } else {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"increment_fail")))));
        }
        m_unkB4 = event->GetDoodad();
        SetState(STATE_INCREMENTING, true);
        SetCurrentValue(m_fCurrentValue + m_fStepValue);
        GetScreen()->GrabFocus(this);
        event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.2f);
        ThrowValueChange();
        return true;
    }
    if ((((doodad & 0x800) && m_iOrientation == 1) || ((doodad & 0x1000) && m_iOrientation == 0)) && !IsState(STATE_INCREMENTING)) {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        if (m_fCurrentValue > m_fMinimumValue) {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"decrement")))));
        } else {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"decrement_fail")))));
        }
        m_unkB4 = event->GetDoodad();
        SetState(STATE_DECREMENTING, true);
        SetCurrentValue(m_fCurrentValue - m_fStepValue);
        GetScreen()->GrabFocus(this);
        event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.2f);
        ThrowValueChange();
        return true;
    }
    if (doodad & 0x4000) {
        int x = 0;
        int y = 0;
        GetScreen()->GetPointerPosition(x, y);
        TransformDeviceToWidget(x, y, x, y);
        if (GetComponentBBox(6).Contains(x, y)) {
            Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"knobdown")))));
            const Toshi::TGUIRectangle& knob = GetComponentBBox(6);
            m_unkB4 = event->GetDoodad();
            SetState(STATE_DRAGGING, true);
            m_unk98 = x - knob.m_iX - knob.m_iWidth / 2;
            m_unk9C = y - knob.m_iY - knob.m_iHeight / 2;
            GetScreen()->GrabPointer(this);
        } else if (GetComponentBBox(5).Contains(x, y)) {
            Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
            if (m_fCurrentValue < m_fMaximumValue) {
                GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                    PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"increment")))));
            } else {
                GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                    PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"increment_fail")))));
            }
            m_unkB4 = event->GetDoodad();
            SetState(STATE_INCREMENTING, true);
            SetCurrentValue(m_fCurrentValue + m_fStepValue);
            GetScreen()->GrabPointer(this);
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.2f);
            ThrowValueChange();
        } else if (GetComponentBBox(4).Contains(x, y)) {
            Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
            if (m_fCurrentValue > m_fMinimumValue) {
                GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                    PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"decrement")))));
            } else {
                GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                    PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"decrement_fail")))));
            }
            m_unkB4 = event->GetDoodad();
            SetState(STATE_DECREMENTING, true);
            SetCurrentValue(m_fCurrentValue - m_fStepValue);
            GetScreen()->GrabPointer(this);
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.2f);
            ThrowValueChange();
        } else if (GetStyle()->GetRootComponent(6).GetStates().Count() > 0) {
            const Toshi::TGUIRectangle& track = GetComponentBBox(1);
            if (track.Contains(x, y)) {
                double fraction;
                if (m_iOrientation == 0) {
                    fraction = static_cast<float>(x - track.m_iX) / static_cast<float>(track.m_iWidth);
                } else {
                    fraction = static_cast<float>(y - track.m_iY) / static_cast<float>(track.m_iHeight);
                }
                double value = m_fMinimumValue + (m_fMaximumValue - m_fMinimumValue) * fraction;
                if (value != m_fCurrentValue) {
                    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
                    if (value < m_fCurrentValue) {
                        GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                            PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"decrement")))));
                    } else {
                        GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                            PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"increment")))));
                    }
                    SetCurrentValue(static_cast<float>(m_fMinimumValue + (m_fMaximumValue - m_fMinimumValue) * fraction));
                }
                ThrowValueChange();
            }
        }
        return true;
    }
    return false;
}

// While an arrow (part 4 or 5) is held down with the pointer on it, the value goes on changing
bool PGUISliderBar::OnButtonRepeat(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonRepeat(event, doodad) == true) {
        return true;
    }
    if (event->GetDoodad() == m_unkB4 && IsState(STATE_INCREMENTING)) {
        if ((doodad & 0x4000) && IsState(STATE_INCREMENTING)) {
            int x = 0;
            int y = 0;
            GetScreen()->GetPointerPosition(x, y);
            TransformDeviceToWidget(x, y, x, y);
            if (!GetComponentBBox(5).Contains(x, y)) {
                return true;
            }
        }
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        if (m_fCurrentValue < m_fMaximumValue) {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"decrement")))));
        } else {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"decrement_fail")))));
            event->GetSource()->StopRepeat(event->GetDoodad());
        }
        SetCurrentValue(m_fCurrentValue + m_fStepValue);
        ThrowValueChange();
        return true;
    } else if (event->GetDoodad() == m_unkB4 && IsState(STATE_DECREMENTING)) {
        if ((doodad & 0x4000) && IsState(STATE_DECREMENTING)) {
            int x = 0;
            int y = 0;
            GetScreen()->GetPointerPosition(x, y);
            TransformDeviceToWidget(x, y, x, y);
            if (!GetComponentBBox(4).Contains(x, y)) {
                return true;
            }
        }
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        if (m_fCurrentValue > m_fMinimumValue) {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"increment")))));
        } else {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"increment_fail")))));
            event->GetSource()->StopRepeat(event->GetDoodad());
        }
        SetCurrentValue(m_fCurrentValue - m_fStepValue);
        ThrowValueChange();
        return true;
    }
    return false;
}

bool PGUISliderBar::OnButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonRelease(event, doodad) == true) {
        return true;
    }
    if (doodad & 0x4000) {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        SetState(STATE_DRAGGING, false);
        SetState(STATE_INCREMENTING, false);
        SetState(STATE_DECREMENTING, false);
        GetScreen()->ReleasePointer(this);
        GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
            PPropertyName(pool->Get(Toshi::TCString(L"PGUISliderBar")), pool->Get(Toshi::TCString(L"knobup")))));
        return true;
    }
    if (event->GetDoodad() == m_unkB4 && IsState(STATE_INCREMENTING)) {
        GetScreen()->ReleaseFocus(this);
        SetState(STATE_INCREMENTING, false);
        return true;
    }
    if (event->GetDoodad() == m_unkB4 && IsState(STATE_DECREMENTING)) {
        GetScreen()->ReleaseFocus(this);
        SetState(STATE_DECREMENTING, false);
        return true;
    }
    return false;
}
