// PGUIMenuTree (PGUICore.dll): owns a tree of PGUIMenuTreeItem and shows the current level of it as menu dialogs
// on a screen. Only the plain accessors are written so far; the offset-named members stand in for the
// base class and the dialog bookkeeping that the unwritten functions use.
#ifndef PGUIMENUTREE_H
#define PGUIMENUTREE_H
#include "PGUIAPI.h"
#include "TGUIDeserialisable.h"
#include "TGUIScreen.h"
#include "TNodeList.h"

namespace Toshi { class TGUIActionEvent; class PGUIItemChangeEvent; class PGUIRowChangeEvent; class PGUIRowSelectEvent; }

class PGUIMenuDialog;
class PGUIMenuTreeItem;
class PGUIMenuTreeItemStyle;

namespace Toshi {
class TGUIScreen;
class TGUIWidget;
}

// The second vtable (6 slots, +0x04) is TGUIInputManager: the menu tree passes the screen's input on to it.
class PGUI_API PGUIMenuTree : public Toshi::TGUIDeserialisable, public Toshi::TGUIInputManager
{
public:
    // The event of the pre-selection emitter (+0x70); AMenuState::OnPreSelectEvent reads +0x00 and writes +0x04.
    struct PreSelectionEvent
    {
        PGUIMenuTreeItem* m_pItem;      // +0x00 name: guess
        bool m_bAllowed;                // +0x04 name: guess (gets DoMenuPreCommand's answer)
    };

    PGUIMenuTree();
    virtual ~PGUIMenuTree();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    void RecurseTree(bool (__stdcall* enter)(PGUIMenuTreeItem*, void*), bool (__stdcall* leave)(PGUIMenuTreeItem*, void*),
                     bool (__stdcall* visit)(PGUIMenuTreeItem*, void*), void* data);
    virtual bool Deserialise(const PProperties* properties);            // slot 3
    virtual bool Serialise(PProperties* properties);                    // slot 4
    virtual void SetInterface(Toshi::TGUIInterface* gui);               // slot 9
    virtual Toshi::TGUIInterface* GetInterface() const;                 // slot 10
    virtual PGUIMenuTree* Clone() const;                                // slot 13

    // TGUIInputManager
    virtual bool DoButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad);
    virtual bool DoButtonRepeat(Toshi::TInputInterface::InputEvent* event, int doodad);
    virtual bool DoButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad);
    virtual bool DoAxisMove(Toshi::TInputInterface::InputEvent* event, int doodad);
    virtual bool DoPointerMove(Toshi::TInputInterface::InputEvent* event, int doodad);
    virtual void DoRolloverUpdate();

#ifdef PGUICORE_EXPORTS
    PGUIMenuTreeItem* GetSelectedItem() const;
#else
    // inline here: SimJP reads the member and does not import the function
    PGUIMenuTreeItem* GetSelectedItem() const { return m_pSelectedItem; }
#endif
    PGUIMenuTreeItem* GetRootItem();
    void SetSelectedItem(PGUIMenuTreeItem* item);
    void Reset();
#ifdef PGUICORE_EXPORTS
    bool IsInvoked();
#else
    // inline here: SimJP reads the member and does not import the function
    bool IsInvoked() { return m_bInvoked; }
#endif
    PGUIMenuDialog* GetCurrentMenu();
    Toshi::TGUIScreen* GetScreen() const;

    int GetScreenMarginLeft() const { return m_iMarginLeft; }
    int GetScreenMarginRight() const { return m_iMarginRight; }
    int GetScreenMarginTop() const { return m_iMarginTop; }
    int GetScreenMarginBottom() const { return m_iMarginBottom; }

    void SetScreenMarginLeft(int margin);
    void SetScreenMarginRight(int margin);
    void SetScreenMarginTop(int margin);
    void SetScreenMarginBottom(int margin);
    void SetScreenMargins(int left, int right, int top, int bottom);
    void SetScreen(Toshi::TGUIScreen* screen);
    void ScrollMenu(int direction);
    void UpdateMenu(PGUIMenuTreeItem* item);
    unsigned int PropagateState(unsigned int mask, PGUIMenuTreeItem* item);
    void PropagateState(unsigned int mask, unsigned int value, PGUIMenuTreeItem* from, PGUIMenuTreeItem* to);
    bool InvokeMenu(int index, int arg1, int arg2);
    bool InvokeMenu(PGUIMenuTreeItem* item, int arg1, int arg2);
    void DeselectMenu();
    void CancelMenu();

private:
    void DiscardDialog(PGUIMenuDialog* dialog);

public:
    // name: guess (AToolbarHudElement::Init connects its listener to it)
    Toshi::TEmitter<PGUIMenuTree, Toshi::TGUIActionEvent>* GetActionEmitter() { return &m_unk7C; }

protected:
    PGUIMenuTree(const PGUIMenuTree& other);
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

    void AddMenus();
    void RemoveMenus();

protected:
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    friend class AGUIMenu;
    friend class PGUIDiscMenuDialog;
    friend class PGUIMenuBar;
    friend class PGUIMenuDialog;
    friend class AMenuState;


    Toshi::TGUIInterface* m_pInterface;     // +0x08
    Toshi::TGUIScreen* m_pScreen;           // +0x0C
    PGUIMenuTreeItem* m_pRootItem;          // +0x10
    PGUIMenuTreeItem* m_unk14;              // +0x14 the parent of the item InvokeMenu opened
    PGUIMenuTreeItem* m_unk18;                          // +0x18 tested by DeselectMenu before it clears the selection
    PGUIMenuTreeItem* m_pSelectedItem;      // +0x1C
    Toshi::TArray<PGUIMenuDialog*> m_oMenus;    // +0x20 dialog stack
    Toshi::TNodeList<PGUIMenuTreeItemStyle> m_oItemStyles;  // +0x30 name: caller (CreateItemStyleGroup)
    Toshi::TNodeList<Toshi::TGUIWidget> m_oDiscardedDialogs;    // +0x40 dialogs kept for reuse
    unsigned char m_unk50[4];               // +0x50
    int m_iMarginLeft;                      // +0x54
    int m_iMarginRight;                     // +0x58
    int m_iMarginTop;                       // +0x5C
    int m_iMarginBottom;                    // +0x60
    bool m_bUnk64;                          // +0x64
    bool m_bInvoked;                        // +0x65
    unsigned char m_unk66[0x2];    // +0x66
    int m_unk68;    // +0x68
    int m_unk6C;    // +0x6C
    Toshi::TEmitter<PGUIMenuTree, PreSelectionEvent> m_unk70;               // +0x70 AMenuState connects OnPreSelectEvent here
    Toshi::TEmitter<PGUIMenuTree, Toshi::TGUIActionEvent> m_unk7C;          // +0x7C AMenuState connects OnActionEvent here
    Toshi::TEmitter<PGUIMenuTree, Toshi::PGUIItemChangeEvent> m_unk88;      // +0x88

public:
    PGUIMenuTreeItemStyle* CreateItemStyleGroup(const char*, const char*, const char*);

public:
    void DescendMenu();

public:
    void AscendMenu();

public:
    void BackMenu();

public:
    void SelectMenu();

public:
    void FlushOldDialogs();

private:
    PGUIMenuDialog* RecycleDialog(PGUIMenuDialog*);

public:
    PGUIMenuTreeItemStyle* CreateMenuStyleGroup(const char*, const char*, const char*, const char*, const char*, const char*);
};

#endif
