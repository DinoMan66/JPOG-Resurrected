// PGUIDiscMenuDialog (PGUICore.dll): a menu dialog that arranges its entries on a disc (see PGUIDiscLayout).
// Only the property-set accessors are written so far.
#ifndef PGUIDISCMENUDIALOG_H
#define PGUIDISCMENUDIALOG_H
#include "PGUIAPI.h"
#include "PGUIMenuDialog.h"

class PGUI_API PGUIDiscMenuDialog : public PGUIMenuDialog
{
public:
    PGUIDiscMenuDialog();
    virtual ~PGUIDiscMenuDialog();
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
    virtual bool OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad);      // slot 24
    virtual bool OnButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad);    // slot 26
    virtual bool OnAxisMove(Toshi::TInputInterface::InputEvent* event, int doodad);         // slot 28
    virtual PGUIDiscMenuDialog* Clone() const;                          // slot 13
    virtual void Pack();                                                // slot 33
    virtual void Layout(short width, short height);                     // slot 34 (pure in TGUIWidget, not declared there yet)
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();

    virtual void UpdatePosition(int& x, int& y);                        // slot 43

protected:
    virtual void UpdateSelection();                                     // slot 46
    PGUIDiscMenuDialog(const PGUIDiscMenuDialog& other);

    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    void* m_unkF4;                                          // +0xF4 (cleared by the copy constructor)
};

#endif
