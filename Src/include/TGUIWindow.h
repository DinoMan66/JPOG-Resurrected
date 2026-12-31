// Toshi::TGUIWindow (TGuiInterface.dll): a widget that owns a group of children and decides which of them
// has the focus. The default focus is the child that gets the focus whenever the window is shown or
// activated again. TGUIWindow is abstract (its Clone is still pure), so the dialogs derive from it.
// Size 0xA4.
#ifndef TGUIWINDOW_H
#define TGUIWINDOW_H
#include "TGUIAPI.h"
#include "TGUIWidget.h"
#include "TSortedArray.h"

class PPropertyValue;

namespace Toshi {

class TGUI_API TGUIWindow : public TGUIWidget
{
public:
    TGUIWindow();     // out of line: PGUIDialog's constructor calls it (PGUICore 0x4db0)
    virtual ~TGUIWindow();

    virtual TClass& GetClass() const;                           // slot 0
    virtual bool Deserialise(const PProperties* properties);    // slot 3
    virtual bool Serialise(PProperties* properties);            // slot 4
    virtual bool AcceptsFocus() const { return m_pDefaultFocus != 0; }  // slot 16

protected:
    TGUIWindow(const TGUIWindow& other);
    virtual const TArray<TGUIPropertySpec*>* GetPropertyInfoSet() const { return ms_oPropertySet; }    // slot 11
    // slot 12
    virtual const TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const
    {
        return ms_oPropertySetOrdered;
    }
    virtual void NotifyFocusGained(TGUIWidget* from, TGUIWidget* to);   // slot 22
    virtual void NotifyFocusLost(TGUIWidget* from, TGUIWidget* to);     // slot 21
    virtual void NotifyParentChange(TGUIWidget* parent);                // slot 41

public:
    virtual TGUIWidget* GetAutoFocus();                                 // slot 42
    TGUIWidget* GetDefaultFocus() const { return m_pDefaultFocus; }
    static const TGUIWidgetInfo* GetStaticWidgetInfo() { return ms_widget_info; }
    void SetDefaultFocus(TGUIWidget* widget);
    TGUIWidget* GetFocusNeighbour(TGUIWidget* widget, NeighbourDirection direction) const;
    TGUIWidget* FindFocusNeighbour(TGUIWidget* widget, NeighbourDirection direction) const;
    void SetFocusNeighbour(TGUIWidget* widget, NeighbourDirection direction, TGUIWidget* neighbour);

    // set from the "default_focus" property, which names the child
    bool Val_default_focus_property(const PPropertyValue& value);
    void Set_default_focus_property(const PPropertyValue& value);
    PPropertyValue Get_default_focus_property() const;

    static TClass m_sClass;

private:
    static TObject* __stdcall CreateObject();
    static TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();
    static bool __stdcall clone_stateslaves_callback(TGUIWidget* widget, void* data);

protected:
    static TGUIWidgetInfo* ms_widget_info;
    static TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static TArray<TGUIPropertySpec*>* ms_oPropertySet;

private:
    // one entry of the focus map: where the focus goes from m_pWidget when it moves in m_eDirection
    struct FocusNeighbour
    {
        struct Comparator;      // orders the map by widget, then direction
        FocusNeighbour() {}
        FocusNeighbour(TGUIWidget* widget, NeighbourDirection direction, TGUIWidget* neighbour)
            : m_pWidget(widget), m_eDirection(direction), m_pNeighbour(neighbour) {}
        ~FocusNeighbour() {}

        TGUIWidget* m_pWidget;              // +0x0
        NeighbourDirection m_eDirection;    // +0x4
        TGUIWidget* m_pNeighbour;           // +0x8
    };

    TGUIWidget* m_pDefaultFocus;    // +0x8C
    TGUIWidget* m_pFocus;           // +0x90 the child that will get the focus next
    mutable TSortedArray<FocusNeighbour, FocusNeighbour::Comparator> m_oFocusMap;    // +0x94

protected:
    bool DeserialiseFocusMap(const PProperties*);
    virtual void NotifyDescendantRemoval(TGUIWidget* descendant);        // slot 19

protected:
    bool DeserialiseStateSlaves(const PProperties*);

protected:
    bool SerialiseFocusMap(PProperties*);

private:
    static bool __stdcall serialise_stateslaves_callback(TGUIWidget*, void*);
};

// The focus map is ordered by the widget, then by the direction
struct TGUIWindow::FocusNeighbour::Comparator
{
    static int Compare(const FocusNeighbour& a, const FocusNeighbour& b)
    {
        int order = (int)a.m_pWidget - (int)b.m_pWidget;
        if (order == 0) {
            order = a.m_eDirection - b.m_eDirection;
        }
        return order;
    }
};

} // namespace Toshi
#endif
