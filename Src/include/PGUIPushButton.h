// PGUIPushButton (PGUICore.dll): a button that fires its action when it is pressed.
// Only the property-set accessors are written so far.
#ifndef PGUIPUSHBUTTON_H
#define PGUIPUSHBUTTON_H
#include "PGUIAPI.h"
#include "PGUIButton.h"

class PGUI_API PGUIPushButton : public PGUIButton
{
public:
    PGUIPushButton();
    virtual ~PGUIPushButton();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual void Pack();                                                // slot 33
    virtual void Layout(short width, short height);                     // slot 34

    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();
    virtual PGUIPushButton* Clone() const;                                  // slot 13

protected:
    PGUIPushButton(const PGUIPushButton& other);
    virtual void DoButtonAction();                                      // slot 42
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;
};

// The action events come from PGUIButton's emitter; the handlers of a push button get the push button itself.
inline Toshi::TEmitter<PGUIPushButton, Toshi::TGUIActionEvent>* GetActionEmitter(PGUIPushButton* button)
{
    return reinterpret_cast<Toshi::TEmitter<PGUIPushButton, Toshi::TGUIActionEvent>*>(&button->m_oActionEmitter);
}

// Listens to the push button with this name in a dialog. name: guess; the screens all connect their buttons this way
template <class Owner>
inline void ConnectPushButton(Toshi::TListener<Owner, PGUIPushButton, Toshi::TGUIActionEvent>& listener, Toshi::TGUIWidget* dialog,
                              const char* name, Owner* owner, bool (__stdcall *callback)(Owner*, PGUIPushButton*, Toshi::TGUIActionEvent*))
{
    listener.Connect(GetActionEmitter(static_cast<PGUIPushButton*>(dialog->FindNamedChild(name))), owner, callback, 0);
}

#endif
