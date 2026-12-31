// AToolbarHudElement (SimJP.exe): the toolbar of the HUD.
#ifndef ATOOLBARHUDELEMENT_H
#define ATOOLBARHUDELEMENT_H
#include "AHudElement.h"
#include "AUnitSelection.h"
#include "TPString.h"
#include "TObject.h"

class AGUIMenu;
class AGUIMenuItem;
class PGUIButton;
class PGUIMenuBar;
class PGUIMenuTree;
class PGUIMenuTreeItem;

namespace Toshi
{
class TGUIActionEvent;
class TGUIRolloverEvent;
class TGUIScreen;
}

using Toshi::TClass;
using Toshi::TObject;

class AToolbarHudElement : public AWidgetHudElement
{
    TOSHI_DECLARE_CLASS(AToolbarHudElement)

public:
    AToolbarHudElement();
    virtual ~AToolbarHudElement();
    virtual bool Init();
    virtual void SetHudVisibility(AGUIGameHUD::HUDComponents components);
    static bool __stdcall OnUnitSelection(AToolbarHudElement* element, AUnitSelection* selection, AUnitSelection::UnitSelectionEvent* event);

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) PGUIMenuBar* GetMenuBar()
    {
        return m_pMenuBar;
    }

protected:
    virtual void Imp_Update(float deltaTime);
    virtual void Imp_UpdateAesthetics(float deltaTime);
    void SetSelectedUnit(Toshi::TManagedPtr<AUnitProxy> unit);

private:
    static bool __stdcall OnBackEvent(AToolbarHudElement* element, PGUIButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnActionEvent(AToolbarHudElement* element, PGUIMenuTree* menu, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnRolloverEvent(AToolbarHudElement* element, Toshi::TGUIScreen* screen, Toshi::TGUIRolloverEvent* event);
    static bool __stdcall update_menu_item(PGUIMenuTreeItem* item, void* element);
    void DoMenuCommand(AGUIMenuItem* item);
    void UpdateMenu();

    /* 0x1C */ Toshi::TGUIWidget* m_pBackButton;            // name: caller (Init connects OnBackEvent; shown with a back command)
    /* 0x20 */ PGUIMenuBar* m_pMenuBar;

public:
    /* 0x24 */ Toshi::TGUIWidget* m_pHint;                  // name: guess (OnRolloverEvent copies the button's parameters to it)
    /* 0x28 */ Toshi::TPCString m_oOrdersCommand;           // name: caller (SetSelectedUnit)
    // the menus that the commands below open
    /* 0x2C */ Toshi::TPCString m_oMenu0;
    /* 0x30 */ Toshi::TPCString m_oMenu1;
    /* 0x34 */ Toshi::TPCString m_oMenu2;
    /* 0x38 */ Toshi::TPCString m_oMenu3;
    /* 0x3C */ Toshi::TPCString m_oMenuCommand0;
    /* 0x40 */ Toshi::TPCString m_oMenuCommand1;
    /* 0x44 */ Toshi::TPCString m_oMenuCommand2;
    /* 0x48 */ Toshi::TPCString m_oMenuCommand3;
    /* 0x4C */ Toshi::TPCString m_oStartMenuCommand;
    /* 0x50 */ Toshi::TListener<AToolbarHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent> m_oUnitSelectionListener;
    Toshi::TListener<AToolbarHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent>& GetUnitSelectionListener();

private:
    /* 0x64 */ Toshi::TListener<AToolbarHudElement, PGUIButton, Toshi::TGUIActionEvent> m_oBackListener;
    /* 0x78 */ Toshi::TListener<AToolbarHudElement, PGUIMenuTree, Toshi::TGUIActionEvent> m_oActionListener;
    /* 0x8C */ Toshi::TListener<AToolbarHudElement, Toshi::TGUIScreen, Toshi::TGUIRolloverEvent> m_oRolloverListener;
    /* 0xA0 */ bool m_bShowBackButton;
    /* 0xA1 */ bool m_bShowMenuBar;
    /* 0xA4 */ AGUIMenu* m_pMenu;
    /* 0xA8 */ PGUIMenuTreeItem* m_pUnitMenu;               // the orders of the selected unit, part of the menu while it is selected
    /* 0xAC */ Toshi::TManagedPtr<AUnitProxy> m_oSelectedUnit;
};

#endif
