// PGUIButton (PGUICore.dll): the base of the clickable widgets. It adds a "pressed" state bit and an emitter
// (at +0x8C) that tells listeners when the button was pressed. Only the accessors are written so far.
#ifndef PGUIBUTTON_H
#define PGUIBUTTON_H
#include "PGUIAPI.h"
#include "TGUIWidget.h"
#include "TGUIActionEvent.h"

class PGUI_API PGUIButton : public Toshi::TGUIWidget
{
public:
    PGUIButton();
    virtual ~PGUIButton();                                              // slot 2
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();
    // Bit of the widget state, added to the ones TGUIWidget defines
    enum
    {
        STATE_PRESSED = 0x20
    };

    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual bool AcceptsFocus() const;                                  // slot 16

    bool IsPressed() const;
    void SetPressed(bool pressed);

protected:
    PGUIButton(const PGUIButton& other);
public:
    virtual bool OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad);     // slot 24
protected:
    virtual void DoButtonAction() = 0;                                  // slot 42

public:
    Toshi::TEmitter<PGUIButton, Toshi::TGUIActionEvent> m_oActionEmitter;  // +0x8C tells listeners the button acted

protected:
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    // PGUIButton is abstract, so its factory functions create nothing
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);


public:
    virtual bool OnButtonRelease(Toshi::TInputInterface::InputEvent*, int);
};

// Listens to the button with this name in a dialog (see ConnectPushButton in PGUIPushButton.h). name: guess
template <class Owner>
inline void ConnectButton(Toshi::TListener<Owner, PGUIButton, Toshi::TGUIActionEvent>& listener, Toshi::TGUIWidget* dialog,
                          const char* name, Owner* owner, bool (__stdcall *callback)(Owner*, PGUIButton*, Toshi::TGUIActionEvent*))
{
    listener.Connect(&static_cast<PGUIButton*>(dialog->FindNamedChild(name))->m_oActionEmitter, owner, callback, 0);
}

#endif
