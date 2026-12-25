// PGUIDialog (PGUICore.dll): a window that is shown on top of the screen and holds other widgets.
// Only the accessors are written so far.
#ifndef PGUIDIALOG_H
#define PGUIDIALOG_H
#include "PGUIAPI.h"
#include "TGUIWindow.h"

class PGUI_API PGUIDialog : public Toshi::TGUIWindow
{
public:
    PGUIDialog();
    virtual ~PGUIDialog();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();
    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual PGUIDialog* Clone() const;                                  // slot 13
    virtual void Pack();                                                // slot 33
    virtual void Layout(short width, short height);                     // slot 34
    virtual bool AllowsChildren() const;                                // slot 15

protected:
    PGUIDialog(const PGUIDialog& other);
    virtual bool OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad);  // slot 24
    virtual bool OnButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad);    // slot 26
    virtual bool OnPointerMove(int x, int y);                           // slot 29
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    bool m_bUnkA4;                          // +0xA4 set while a button is held (pointer drag)
    unsigned char m_unkA5[3];               // +0xA5
    int m_iPressPointerX;                   // +0xA8 pointer position when the button was pressed
    int m_iPressPointerY;                   // +0xAC
};

#endif
