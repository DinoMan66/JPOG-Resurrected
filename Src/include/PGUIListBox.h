// PGUIListBox (PGUICore.dll): a widget that shows a scrollable list of PGUIListItem entries built from a
// list of PGUIItemData. Only the accessors are written so far; the bytes between the known members are unknown.
#ifndef PGUILISTBOX_H
#define PGUILISTBOX_H
#include "PGUIAPI.h"
#include "TGUIWidget.h"
#include "TNodeList.h"
#include "PGUIItemData.h"

namespace Toshi { class TGUIActionEvent; class PGUIItemChangeEvent; class PGUIRowChangeEvent; class PGUIRowSelectEvent; }



namespace Toshi {
class TGUIStyle;
}
class PGUIListItem;
class PGUISliderBar;
class PPropertyValue;

class PGUI_API PGUIListBox : public Toshi::TGUIWidget
{
    friend class ALoadSaveStateWin;     // DeleteGame removes an item through RemoveItemImpl
public:
    PGUIListBox();
    virtual ~PGUIListBox();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    virtual PGUIListBox* Clone() const;                                  // slot 13
    bool Val_scrollbarpos_property(const PPropertyValue& value);
    bool Val_orientation_property(const PPropertyValue& value);
    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual void Pack();                                                // slot 33
    virtual void Layout(short width, short height);                     // slot 34
    // How the items are arranged and how many can be selected; the enumerator values are not known yet
    enum ArrangeMode
    {
    };

    enum SelectionMode
    {
    };

    // Bits of the widget state, added to the ones TGUIWidget defines
    enum
    {
        STATE_SCROLLABLE_BACKWARD = 0x20,
        STATE_SCROLLABLE_FORWARD = 0x40
    };

    virtual bool ManagesChildren() const;                               // slot 14
    virtual bool AcceptsFocus() const;                                  // slot 16
    virtual Toshi::TGUIWidget* AllowsFocus(Toshi::TGUIWidget* from);    // slot 17
    void SelectItemAtPoint(int x, int y);

#ifdef PGUICORE_EXPORTS
    Toshi::TNodeList<PGUIItemData>* GetItemData();
#else
    // inline here: SimJP reads the member and does not import the function
    Toshi::TNodeList<PGUIItemData>* GetItemData() { return &m_oItemData; }
#endif
#ifdef PGUICORE_EXPORTS
    PGUIItemData* GetSelectedItem();
#else
    // inline here: SimJP reads the member and does not import the function
    PGUIItemData* GetSelectedItem() { return m_pSelectedItem; }
#endif
    SelectionMode GetSelectionMode() const;
    bool GetHoverSelectMode() const;
    Toshi::TGUIStyle* GetScrollBarStyle() const;
    Toshi::TGUIStyle* GetListItemStyle() const;
#ifdef PGUICORE_EXPORTS
    PGUIItemData* GetBlankItem();
    void SetBlankItem(PGUIItemData* item);
#else
    // inline here: SimJP reads and writes the member and does not import the functions
    PGUIItemData* GetBlankItem() { return m_pBlankItem; }
    void SetBlankItem(PGUIItemData* item) { m_pBlankItem = item; }
#endif
    void SetSelectionMode(SelectionMode mode);
#ifdef PGUICORE_EXPORTS
    void SetHoverSelectMode(bool hover);
#else
    // inline here: AFossilMarketDialog's constructor writes the member and does not import the function
    void SetHoverSelectMode(bool hover) { m_bHoverSelect = hover; }
#endif
    void SetScrollBarPosition(int position);
    void SetScrollBarPosition(Placement position) { m_eScrollBarPosition = position; }
    void SetOrientation(int mode);
    void SetOrientation(ArrangeMode mode) { m_eArrangeMode = mode; }
    PGUISliderBar* GetScrollBar();

    PPropertyValue Get_scrollbarpos_property() const;
    void Set_scrollbarpos_property(const PPropertyValue& value);
    PPropertyValue Get_orientation_property() const;
    void Set_orientation_property(const PPropertyValue& value);
    bool Val_selectionmode_property(const PPropertyValue& value);
    PPropertyValue Get_selectionmode_property() const;
    void Set_selectionmode_property(const PPropertyValue& value);
    bool IsScrollableBackward() const;
    bool IsScrollableForward() const;
    void SetScrollableBackward(bool value);
    void SetScrollableForward(bool value);
    void SetListItemStyle(Toshi::TGUIStyle* style);
    void SetListItemStyle(const Toshi::TPCString& name);
    void SetScrollBarStyle(Toshi::TGUIStyle* style);
    void SetScrollBarStyle(const Toshi::TPCString& name);
    bool Val_scrollbarstyle_property(const PPropertyValue& value);
    PPropertyValue Get_scrollbarstyle_property() const;
    void Set_scrollbarstyle_property(const PPropertyValue& value);
    bool Val_listitemstyle_property(const PPropertyValue& value);
    PPropertyValue Get_listitemstyle_property() const;
    void Set_listitemstyle_property(const PPropertyValue& value);
    void DeleteItemList();
    bool IsItemVisible(PGUIItemData* item);
    void EnsureVisible(PGUIItemData* item);
    void RemoveItem(PGUIItemData* item);
#ifdef PGUICORE_EXPORTS
    void SelectItem(PGUIItemData* item);
    void AddItem(PGUIItemData* item);
    void RemoveAllItems();
#else
    // inline here: SimJP calls the Impl functions
    void SelectItem(PGUIItemData* item) { SelectItemImpl(item); }
    void AddItem(PGUIItemData* item) { AddItemImpl(item); }
    void RemoveAllItems() { RemoveAllItemsImpl(); }
#endif
    PGUIListItem* GetFirstItemWidget();
    Toshi::TEmitter<PGUIListBox, Toshi::PGUIItemChangeEvent>* GetItemChangeEmitter() { return &m_oItemChangeEmitter; }  // name: guess, from m_oItemChangeEmitter
    Toshi::TEmitter<PGUIListBox, Toshi::TGUIActionEvent>* GetSelectEmitter() { return &m_oSelectEmitter; }      // name: guess, from m_oSelectEmitter
    void SizeToFit(int rows, int columns);
    void RefreshItemList();
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();

protected:
    virtual bool DeserialiseChildren(const PProperties* properties);   // slot 37
    virtual bool SerialiseChildren(PProperties* properties);           // slot 40
    PGUIListBox(const PGUIListBox& other);
    virtual void NotifyFocusLost(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to);       // slot 21
    virtual bool OnButtonRepeat(Toshi::TInputInterface::InputEvent* event, int doodad);  // slot 25
    virtual bool OnPointerMove(int x, int y);                           // slot 29
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

    bool DoButtonEvent(Toshi::TInputInterface::InputEvent* event, int doodad);
    void SetFirstItem(PGUIItemData* item);
    PGUIListItem* FindItemWidget(PGUIItemData* item);
    PGUIItemData* FindWidgetItem(PGUIListItem* widget);
    void AddItemImpl(PGUIItemData* item);
    void RemoveAllItemsImpl();
    void RemoveItemImpl(PGUIItemData* item);
    void SelectItemImpl(PGUIItemData* item);
    void EnsureVisibleImpl(PGUIItemData* item);

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    Toshi::TEmitter<PGUIListBox, Toshi::PGUIItemChangeEvent> m_oItemChangeEmitter;  // +0x8C name: guess (from the callbacks OnItemChange)
    Toshi::TEmitter<PGUIListBox, Toshi::TGUIActionEvent> m_oSelectEmitter;          // +0x98 name: caller (AFossilMarketDialog::OnActivate)
    ArrangeMode m_eArrangeMode;                     // +0xA4
    Placement m_eScrollBarPosition;                 // +0xA8
    Toshi::TGUIStyle* m_pScrollBarStyle;            // +0xAC
    Toshi::TGUIStyle* m_pListItemStyle;             // +0xB0
    PGUIItemData* m_pBlankItem;                     // +0xB4
    PGUIItemData* m_pFirstItem;                     // +0xB8
    PGUIItemData* m_pSelectedItem;                  // +0xBC
    PGUIListItem* m_pSelectedWidget;                // +0xC0 the widget that shows the selected item. name: caller (RefreshItemList)
    Toshi::TNodeList<PGUIItemData> m_oItemData;     // +0xC4
    int m_unkD4;                                    // +0xD4 zero until GenerateItemList has made the item widgets
    int m_iNumVisibleItems;                         // +0xD8 name: caller (RefreshItemList)
    int m_unkDC;                                    // +0xDC
    int m_iColumnCount;                             // +0xE0 of the grid. name: caller (DoButtonEvent)
    int m_iFirstItemWidget;                         // +0xE4 the children before it are not items. name: caller (GetFirstItemWidget)
    bool m_bHasScrollBar;                           // +0xE8
    bool m_bHoverSelect;                            // +0xE9
    unsigned char m_unkEA[2];                       // +0xEA
    SelectionMode m_eSelectionMode;                 // +0xEC
    int m_iItemWidth;                               // +0xF0 names: caller (SizeToFit)
    int m_iItemHeight;                              // +0xF4


protected:
    void GenerateItemList();

protected:
    bool Navigate(Toshi::TInputInterface::InputEvent*, int);

protected:
    virtual bool OnButtonPress(Toshi::TInputInterface::InputEvent*, int);

protected:
    virtual void NotifyFocusGained(Toshi::TGUIWidget*, Toshi::TGUIWidget*);

protected:
    Toshi::TGUIWidget* MakeNewItem();

protected:
    void HitSelectedItem();

public:
    void SizeToFit(int);
};

#endif
