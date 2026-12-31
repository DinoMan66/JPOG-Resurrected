// PGUISliderBar (PGUICore.dll): a widget with a draggable handle that picks a value between a minimum and
// a maximum, in steps. Only the accessors are written so far.
#ifndef PGUISLIDERBAR_H
#define PGUISLIDERBAR_H
#include "PGUIAPI.h"
#include "TGUIWidget.h"
#include "TMath.h"

class PPropertyValue;
namespace Toshi { class TGUIValueChangeEvent; }

class PGUI_API PGUISliderBar : public Toshi::TGUIWidget
{
public:
    PGUISliderBar();
    virtual ~PGUISliderBar();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    virtual PGUISliderBar* Clone() const;                                  // slot 13
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();
    bool Val_orientation_property(const PPropertyValue& value);
    // Bits of the widget state, added to the ones TGUIWidget defines
    enum
    {
        STATE_DRAGGING = 0x20,
        STATE_INCREMENTING = 0x40,
        STATE_DECREMENTING = 0x80,
        STATE_CAN_INCREMENT = 0x100,
        STATE_CAN_DECREMENT = 0x200
    };

    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual void Pack();                                                // slot 33
    virtual void Layout(short width, short height);                     // slot 34
    virtual bool AcceptsFocus() const;                                  // slot 16

    float GetStepValue() const;
    float GetMaximumValue() const;
    float GetMinimumValue() const;
    float GetCurrentValue() const;
    bool IsCanIncrement() const;
    bool IsCanDecrement() const;
    bool IsIncrementing() const;
    bool IsDragging() const;
    bool IsDecrementing() const;
    void SetMinimumValue(float value);
    void SetMaximumValue(float value);
    void SetCurrentValue(float value);
    void SetRange(float minimum, float maximum);
    void SetCanIncrement(bool value);
    void SetCanDecrement(bool value);
    void SetIncrementing(bool value);
    void SetDecrementing(bool value);
    void SetDragging(bool value);
    void SetOrientation(int orientation);
    void SetOrientation(Orientation orientation) { m_iOrientation = orientation; }
    void SetStepValue(float value);

    PPropertyValue Get_orientation_property() const;
    void Set_orientation_property(const PPropertyValue& value);
    bool Val_valuestep_property(const PPropertyValue& value);
    PPropertyValue Get_valuestep_property() const;
    void Set_valuestep_property(const PPropertyValue& value);
    bool Val_valuecurr_property(const PPropertyValue& value);
    PPropertyValue Get_valuecurr_property() const;
    void Set_valuecurr_property(const PPropertyValue& value);
    bool Val_valuemax_property(const PPropertyValue& value);
    PPropertyValue Get_valuemax_property() const;
    void Set_valuemax_property(const PPropertyValue& value);
    bool Val_valuemin_property(const PPropertyValue& value);
    PPropertyValue Get_valuemin_property() const;
    void Set_valuemin_property(const PPropertyValue& value);

protected:
    PGUISliderBar(const PGUISliderBar& other);
    virtual void NotifyFocusLost(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to);       // slot 21
    void PackComponents();
    void LayoutComponents(int& width, int& height);
    void ThrowValueChange();
    void UpdateKnob();

    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

public:
    Toshi::TEmitter<PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oValueChangeEmitter;  // +0x8C name: guess

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    int m_unk98;                        // +0x98
    int m_unk9C;                        // +0x9C
    float m_fMinimumValue;              // +0xA0
    float m_fMaximumValue;              // +0xA4
    float m_fCurrentValue;              // +0xA8
    float m_fStepValue;                 // +0xAC
    int m_iOrientation;                 // +0xB0
    int m_unkB4;                        // +0xB4


public:
    virtual bool OnPointerMove(int, int);

public:
    virtual bool OnButtonPress(Toshi::TInputInterface::InputEvent*, int);

public:
    virtual bool OnButtonRepeat(Toshi::TInputInterface::InputEvent*, int);

public:
    virtual bool OnButtonRelease(Toshi::TInputInterface::InputEvent*, int);
};

#ifndef PGUICORE_EXPORTS
// The game has these functions inline, so the original header holds them.
inline float PGUISliderBar::GetCurrentValue() const
{
    return m_fCurrentValue;
}

inline void PGUISliderBar::SetCurrentValue(float value)
{
    m_fCurrentValue = Toshi::TMath::Max(m_fMinimumValue, Toshi::TMath::Min(m_fMaximumValue, value));
    UpdateKnob();
}

inline void PGUISliderBar::SetMaximumValue(float value)
{
    m_fMaximumValue = Toshi::TMath::Max(value, m_fMinimumValue);
    m_fCurrentValue = Toshi::TMath::Min(m_fCurrentValue, m_fMaximumValue);
    UpdateKnob();
}

inline void PGUISliderBar::SetMinimumValue(float value)
{
    m_fMinimumValue = Toshi::TMath::Min(value, m_fMaximumValue);
    m_fCurrentValue = Toshi::TMath::Max(m_fMinimumValue, m_fCurrentValue);
    UpdateKnob();
}

inline void PGUISliderBar::SetRange(float minimum, float maximum)
{
    m_fMinimumValue = minimum;
    m_fMaximumValue = Toshi::TMath::Max(minimum, maximum);
    m_fCurrentValue = Toshi::TMath::Max(m_fMinimumValue, Toshi::TMath::Min(m_fMaximumValue, m_fCurrentValue));
    UpdateKnob();
}

inline void PGUISliderBar::SetStepValue(float value)
{
    m_fStepValue = Toshi::TMath::Max(0.0f, value);
}
#endif

#endif
