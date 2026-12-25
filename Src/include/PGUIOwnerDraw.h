// PGUIOwnerDraw (PGUICore.dll): a panel whose painting and packing are done by a callback object the owner
// supplies. Only the accessors are written so far.
#ifndef PGUIOWNERDRAW_H
#define PGUIOWNERDRAW_H
#include "PGUIAPI.h"
#include "PGUIPanel.h"

class PGUI_API PGUIOwnerDraw : public PGUIPanel
{
public:
    PGUIOwnerDraw();
    virtual ~PGUIOwnerDraw();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();
    class CallBack
    {
    public:
        virtual void Pack(PGUIOwnerDraw* owner) = 0;                                                    // slot 0
        // name: guess (high) - PGUIOwnerDraw::Layout calls it when the panel sizes itself from its content
        virtual void Layout(PGUIOwnerDraw* owner) = 0;                                                  // slot 1
        virtual void Paint(PGUIOwnerDraw* owner, Toshi::TGUIDisplayContext* context) = 0;               // slot 2
    };

    CallBack* GetCallBack();
    CallBack* SetCallBack(CallBack* callBack);
    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual PGUIOwnerDraw* Clone() const;                               // slot 13
    virtual void Pack();                                                // slot 33
    virtual void Layout(short width, short height);                     // slot 34 (pure in TGUIWidget, not declared there yet)
    virtual void Paint(Toshi::TGUIDisplayContext* context);             // slot 42 (first added by this class)

protected:
    PGUIOwnerDraw(const PGUIOwnerDraw& other);

    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    CallBack* m_pCallBack;      // +0x8C
};

#endif
