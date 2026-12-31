// PGUITableBox (PGUICore.dll): a panel that shows rows of PGUIRowData in columns, with a selection.
// Only the accessors are written so far; the bytes between the known members are unknown.
#ifndef PGUITABLEBOX_H
#define PGUITABLEBOX_H
#include "PGUIAPI.h"
#include "PGUIPanel.h"
#include "PGUIRowData.h"
#include "TGUIRectangle.h"

namespace Toshi { class TGUIActionEvent; class PGUIItemChangeEvent; class PGUIRowChangeEvent; class PGUIRowSelectEvent; }

class PPropertyValue;

class PGUI_API PGUITableBox : public PGUIPanel
{
public:
    PGUITableBox();
    virtual ~PGUITableBox();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    virtual PGUITableBox* Clone() const;                                  // slot 13
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();
    // How many rows can be selected; the enumerator values are not known yet
    enum SelectionMode
    {
    };

    // Bit of the widget state, added to the ones TGUIWidget defines
    enum
    {
        STATE_SCROLLABLE_BACKWARD = 0x40,
        STATE_SCROLLABLE_FORWARD = 0x80
    };

    virtual bool AcceptsFocus() const;                                  // slot 16

#ifdef PGUICORE_EXPORTS
    Toshi::TNodeList<PGUIRowData>* GetItemData();
#else
    // inline here: SimJP reads the member and does not import the function
    Toshi::TNodeList<PGUIRowData>* GetItemData() { return &m_oRows; }
#endif
#ifdef PGUICORE_EXPORTS
    PGUIRowData* GetSelectedItem();
#else
    // inline here: SimJP reads the member and does not import the function
    PGUIRowData* GetSelectedItem() { return m_pSelectedRow; }
#endif
    SelectionMode GetSelectionMode() const;
    bool GetHoverSelectMode() const;
#ifdef PGUICORE_EXPORTS
    int GetColumnCount() const;
#else
    // inline here: SimJP reads the member and does not import the function
    int GetColumnCount() const { return m_iColumnCount; }
#endif
    void SetSelectionMode(SelectionMode mode);

    bool Val_selectionmode_property(const PPropertyValue& value);
    PPropertyValue Get_selectionmode_property() const;
    void Set_selectionmode_property(const PPropertyValue& value);
    bool Val_columns_property(const PPropertyValue& value);
    PPropertyValue Get_columns_property() const;
    void Set_columns_property(const PPropertyValue& value);
#ifdef PGUICORE_EXPORTS
    void SetHoverSelectMode(bool hover);
#else
    // inline here: SimJP writes the member and does not import the function
    void SetHoverSelectMode(bool hover) { m_bHoverSelect = hover; }
#endif
    Toshi::TEmitter<PGUITableBox, Toshi::PGUIRowChangeEvent>* GetRowChangeEmitter() { return &m_oRowChangeEmitter; }  // names: guess
    Toshi::TEmitter<PGUITableBox, Toshi::PGUIRowSelectEvent>* GetRowSelectEmitter() { return &m_oRowSelectEmitter; }
    bool IsScrollableBackward() const;
    bool IsScrollableForward() const;
    void SetScrollableBackward(bool value);
    void SetScrollableForward(bool value);
    void EnsureVisible(PGUIRowData* row);
    void SelectItem(PGUIRowData* row);
    void RemoveAllItems();
    void RemoveItem(PGUIRowData* row);
    void AddItem(PGUIRowData* row);
    void RefreshItemList();
    bool IsItemVisible(PGUIRowData* row);
    void SelectItemAtPoint(int x, int y);
    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual void Pack();                                                // slot 33
    virtual void Layout(short width, short height);                     // slot 34

    virtual void Flush();                                               // slot 42 (first added by this class)

    void Initialise();

protected:
    PGUITableBox(const PGUITableBox& other);
    virtual void NotifyFocusLost(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to);       // slot 21
    virtual void NotifyFocusGained(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to);     // slot 22
    virtual bool OnButtonRepeat(Toshi::TInputInterface::InputEvent* event, int doodad);  // slot 25
    virtual bool OnPointerMove(int x, int y);                                           // slot 29
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

    bool DoButtonEvent(Toshi::TInputInterface::InputEvent* event, int doodad);
    void SetFirstItem(PGUIRowData* row);
    void EnsureVisibleImpl(PGUIRowData* row);
    void SelectItemImpl(PGUIRowData* row);
    void RemoveAllItemsImpl();
    void RemoveItemImpl(PGUIRowData* row);
    void AddItemImpl(PGUIRowData* row);
    void UpdateWidgetWidths();
    void InsertStampWidgets();
    void RemoveStampWidgets();

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    Toshi::TEmitter<PGUITableBox, Toshi::PGUIRowChangeEvent> m_oRowChangeEmitter;   // +0x8C names: caller (AStructureSummaryDialog::Initialise)
    Toshi::TEmitter<PGUITableBox, Toshi::PGUIRowSelectEvent> m_oRowSelectEmitter;   // +0x98
    int m_iColumnCount;                             // +0xA4
    Toshi::TNodeList<PGUIRowData> m_oRows;          // +0xA8
    Toshi::TGUIWidget** m_ppStampWidgets;           // +0xB8 one stamp widget per column; name: export InsertStampWidgets (high)
    int* m_piColumnWidths;                          // +0xBC width of each column widget; name: export UpdateWidgetWidths (high)
    PGUIRowData* m_pFirstRow;                       // +0xC0
    PGUIRowData* m_unkC4;                           // +0xC4
    PGUIRowData* m_pSelectedRow;                    // +0xC8
    int m_iNumVisibleRows;                          // +0xCC name: caller (SelectItemAtPoint)
    int m_iOrientation;                             // +0xD0 name: guess (Pack puts the arrows beside or above the rows)
    bool m_bHoverSelect;                            // +0xD4
    unsigned char m_unkD5[3];                       // +0xD5
    SelectionMode m_eSelectionMode;                 // +0xD8
    Toshi::TArray<Toshi::TGUIRectangle> m_oRowBBoxes;   // +0xDC where the visible rows are. name: caller (SelectItemAtPoint)


public:
    bool FindItemAtPoint(int, int, PGUIRowData*&, int&);

protected:
    int UpdateWidgets(PGUIRowData*);

public:
    virtual bool OnPaint(Toshi::TGUIDisplayContext*);

protected:
    virtual bool OnButtonPress(Toshi::TInputInterface::InputEvent*, int);

protected:
    bool Navigate(Toshi::TInputInterface::InputEvent*, int);
};

#ifndef PGUICORE_EXPORTS
// The game has these functions inline, so the original header holds them.
inline void PGUITableBox::SetSelectionMode(SelectionMode mode)
{
    m_eSelectionMode = mode;
}

inline void PGUITableBox::SelectItem(PGUIRowData* row)
{
    SelectItemImpl(row);
    RefreshItemList();
}

inline void PGUITableBox::RemoveAllItems()
{
    RemoveAllItemsImpl();
    RefreshItemList();
}

inline void PGUITableBox::AddItem(PGUIRowData* row)
{
    AddItemImpl(row);
}
#endif

#endif
