// PGUIMenuDialog (PGUICore.dll): a dialog that shows a PGUIMenuTree. It remembers the menu tree, the root
// item that is shown and the button that is selected. Only the accessors are written so far.
#ifndef PGUIMENUDIALOG_H
#define PGUIMENUDIALOG_H
#include "PGUIAPI.h"
#include "PGUIDialog.h"
#include "PGUIItemData.h"
#include "TListenerList.h"

class PGUIButton;
class PGUIMenuTree;
namespace Toshi { class TGUIActionEvent; }

class PGUI_API PGUIMenuDialog : public PGUIDialog
{
public:
    PGUIMenuDialog();
    virtual ~PGUIMenuDialog();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    virtual PGUIMenuDialog* Clone() const;                                  // slot 13
    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    virtual bool AcceptsFocus() const;                                  // slot 16
    virtual void NotifyFocusLost(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to);       // slot 21
    virtual void NotifyFocusGained(Toshi::TGUIWidget* from, Toshi::TGUIWidget* to);     // slot 22
    virtual bool OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad);      // slot 24
    virtual bool OnButtonRepeat(Toshi::TInputInterface::InputEvent* event, int doodad);     // slot 25
    virtual bool OnButtonRelease(Toshi::TInputInterface::InputEvent* event, int doodad);    // slot 26
    virtual void Pack();                                                // slot 33
    virtual void Layout(short width, short height);                     // slot 34 (pure in TGUIWidget, not declared there yet)
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();

    PGUIMenuTreeItem* GetRootItem() const;
    void SetRootItem(PGUIMenuTreeItem* item);
    void SetSelectedItem(PGUIMenuTreeItem* item);
    Toshi::TGUIWidget* GetSelectedButton();
    void SetDisplayMode(PGUIMenuTreeItemStyle::DisplayLevel level);
    void SetMenuTree(PGUIMenuTree* tree);
    PGUIMenuTreeItem* GetItemAtIndex(int index) const;
    virtual void UpdatePosition(int& x, int& y);                                   // slot 43
    virtual PGUIMenuTreeItem* FindItemData(Toshi::TGUIWidget* widget);     // slot 44

protected:
    virtual void SetSelectedButton(Toshi::TGUIWidget* button);              // slot 45
    virtual void UpdateSelection();                                         // slot 46
    virtual void UpdateMenu();                                              // slot 47
    PGUIMenuDialog(const PGUIMenuDialog& other);

    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;

private:
    void DiscardButton(Toshi::TGUIWidget* button);
    static bool __stdcall OnButtonAction(PGUIMenuDialog* menuDialog, PGUIButton* button, Toshi::TGUIActionEvent* event);   // 0xf3f0, the button listeners' callback

protected:
    friend class PGUIMenuTree;      // UpdateMenu sets the first and the last of these members

    PGUIMenuTree* m_pMenuTree;                              // +0xB0
    PGUIMenuTreeItem* m_pRootItem;                          // +0xB4
    PGUIMenuTreeItem* m_pSelectedItem;                      // +0xB8 name: caller (SetSelectedItem)
    Toshi::TGUIWidget* m_pSelectedButton;                   // +0xBC
    Toshi::TGUIWidget* m_pMenuPanel;                        // +0xC0
    Toshi::TGUIWidget* m_unkC4;                             // +0xC4 "_MenuHeading": shows the root item (UpdateMenu)
    Toshi::TGUIWidget* m_unkC8;                             // +0xC8 shown while an item is selected (SetSelectedButton)
    Toshi::TGUIWidget* m_unkCC;                             // +0xCC shown while no item is selected
    PGUIMenuTreeItemStyle::DisplayLevel m_eDisplayLevel;    // +0xD0
    Toshi::TNodeList<Toshi::TGUIWidget> m_oDiscardedButtons;    // +0xD4 buttons kept for reuse
    Toshi::TListenerList<PGUIMenuDialog, PGUIButton, Toshi::TGUIActionEvent> m_oButtonListeners;    // +0xE4 name: guess

    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    Toshi::TGUIWidget* RecycleButton(Toshi::TGUIStyle*);
};

#endif
