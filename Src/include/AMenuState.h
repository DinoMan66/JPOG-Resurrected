// AMenuState (SimJP.exe): a game state that shows a menu.
#ifndef AMENUSTATE_H
#define AMENUSTATE_H
#include "ARootState.h"
#include "TObject.h"
#include "PGUIMenuTree.h"
#include "AGUICommands.h"
#include "AGUISystem.h"

class AGUIMenu;
class AGUIMenuItem;
class ARootState;

using Toshi::TClass;
using Toshi::TObject;

class AMenuState : public ARootState
{
    TOSHI_DECLARE_CLASS(AMenuState)

public:
    enum MenuPosition
    {
        MENUPOSITION_2 = 2
    };

    AMenuState(AGUISystem::Menu menu);
    AMenuState(AGUIMenu* menu, AGUIMenuItem* item);
    AMenuState(const Toshi::TPCString& command);
    virtual ~AMenuState();

    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual bool ParentAllowed(ARootState& parent);

protected:
    virtual bool DoMenuPreCommand(AGUIMenuItem* menuItem);
    virtual void DoMenuCommand(AGUIMenuItem* menuItem) = 0;
    virtual void DoMenuChange(AGUIMenuItem* menuItem) = 0;
    virtual void UpdateContextButtons();
    virtual MenuPosition GetMenuPosition() = 0;

public:
    static bool __stdcall OnItemChangeEvent(AMenuState* state, PGUIMenuTree* menuTree, Toshi::PGUIItemChangeEvent* event);
    static bool __stdcall OnPreSelectEvent(AMenuState* state, PGUIMenuTree* menuTree, PGUIMenuTree::PreSelectionEvent* event);
    static bool __stdcall OnActionEvent(AMenuState* state, PGUIMenuTree* menuTree, Toshi::TGUIActionEvent* event);

protected:
    void SetMenu(AGUIMenu* menu, AGUIMenuItem* item);
    void PositionInfoPanel(Toshi::TGUIWidget* panel);

protected:
    /* 0x48 */ AGUIMenu* m_pMenu;
    /* 0x4C */ AGUIMenuItem* m_pMenuItem;
    /* 0x50 */ bool m_bMenuActive;                  // name: guess (set from AGUISystem::ActivateMenu)
    /* 0x54 */ AGUIMenuItem* m_pCurrentItem;        // name: guess (the item the item-change event reports)
    /* 0x58 */ Toshi::TListener<AMenuState, PGUIMenuTree, PGUIMenuTree::PreSelectionEvent> m_oPreSelectListener;
    /* 0x6C */ Toshi::TListener<AMenuState, PGUIMenuTree, Toshi::TGUIActionEvent> m_oActionListener;
    /* 0x80 */ Toshi::TListener<AMenuState, PGUIMenuTree, Toshi::PGUIItemChangeEvent> m_oItemChangeListener;
};

#endif
