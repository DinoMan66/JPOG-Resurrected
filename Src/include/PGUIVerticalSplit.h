// PGUIVerticalSplit (PGUICore.dll): a panel that splits its area between two child widgets.
// Only the property-set accessors are written so far.
#ifndef PGUIVERTICALSPLIT_H
#define PGUIVERTICALSPLIT_H
#include "PGUIAPI.h"
#include "PGUIPanel.h"

class PPropertyValue;

class PGUI_API PGUIVerticalSplit : public PGUIPanel
{
public:
    PGUIVerticalSplit();
    virtual ~PGUIVerticalSplit();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();
    bool Val_stretchleft_property(const PPropertyValue& value);
    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual PGUIVerticalSplit* Clone() const;                                   // slot 13
    virtual void Pack();                                                // slot 33
    virtual void Layout(short width, short height);                     // slot 34
    Toshi::TGUIWidget* GetLeftWidget() const;
    Toshi::TGUIWidget* GetRightWidget() const;

    PPropertyValue Get_stretchleft_property() const;
    void Set_stretchleft_property(const PPropertyValue& value);
    PPropertyValue Get_stretchright_property() const;
    void Set_stretchright_property(const PPropertyValue& value);

protected:
    PGUIVerticalSplit(const PGUIVerticalSplit& other);

    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    float m_fStretchLeft;                     // +0x8C
    float m_fStretchRight;                     // +0x90


public:
    bool Val_stretchright_property(const PPropertyValue&);
};

#endif
