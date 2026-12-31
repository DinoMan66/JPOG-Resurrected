// PGUIMenuBar (PGUICore.dll): a panel that shows the top level of a PGUIMenuTree as a bar of buttons.
// Only the accessors are written so far.
#ifndef PGUIMENUBAR_H
#define PGUIMENUBAR_H
#include "PGUIAPI.h"
#include "PGUIPanel.h"
#include "PGUIItemData.h"
#include "TListenerList.h"

class PGUIButton;
class PGUIMenuTree;
namespace Toshi { class TGUIActionEvent; }
class PGUIMenuTreeItem;

class PGUI_API PGUIMenuBar : public PGUIPanel
{
public:
    PGUIMenuBar();
    virtual ~PGUIMenuBar();
    virtual Toshi::TClass& GetClass() const;      // slot 0
    static Toshi::TClass m_sClass;

private:
    static Toshi::TObject* __stdcall CreateObject();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();

public:
    virtual PGUIMenuBar* Clone() const;                                  // slot 13
    static const Toshi::TGUIWidgetInfo* GetStaticWidgetInfo();
    virtual bool Deserialise(const PProperties* properties);     // slot 3
    virtual bool Serialise(PProperties* properties);             // slot 4
    Toshi::TGUIWidget* GetSelectedButton();
    PGUIMenuTreeItem* GetRootItem() const;
    PGUIMenuTree* GetMenuTree() const;
    // In-class inline: AToolbarHudElement::Init has it inlined.
    __declspec(dllexport) void SetMenuTree(PGUIMenuTree* tree) { m_pMenuTree = tree; }
    void SetRootItem(PGUIMenuTreeItem* item);
    void SetSelectedItem(PGUIMenuTreeItem* item);
    void UpdateMenu();
    virtual PGUIMenuTreeItem* FindItemData(Toshi::TGUIWidget* widget);

protected:
    PGUIMenuBar(const PGUIMenuBar& other);
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;      // slot 11
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;   // slot 12

    void SetSelectedButton(Toshi::TGUIWidget* button);
    void UpdateSelection();

protected:
    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

private:
    void DiscardButton(Toshi::TGUIWidget* button);
    static bool __stdcall OnButtonAction(PGUIMenuBar* menuBar, PGUIButton* button, Toshi::TGUIActionEvent* event);   // 0xdc20, the button listeners' callback
    PGUIMenuTree* m_pMenuTree;                  // +0x8C
    PGUIMenuTreeItem* m_pRootItem;              // +0x90
    PGUIMenuTreeItem* m_pSelectedItem;          // +0x94
    Toshi::TGUIWidget* m_pSelectedButton;       // +0x98
    Toshi::TNodeList<Toshi::TGUIWidget> m_oDiscardedButtons;    // +0x9C buttons kept for reuse
    Toshi::TListenerList<PGUIMenuBar, PGUIButton, Toshi::TGUIActionEvent> m_oButtonListeners;       // +0xAC name: guess


private:
    Toshi::TGUIWidget* RecycleButton(Toshi::TGUIStyle*);
};

#endif
