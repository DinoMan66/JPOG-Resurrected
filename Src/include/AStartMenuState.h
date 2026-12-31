// AStartMenuState (SimJP.exe): the start menu.
#ifndef ASTARTMENUSTATE_H
#define ASTARTMENUSTATE_H
#include "AMenuState.h"
#include "AMessagePopupState.h"
#include "TObject.h"

class AGUIMenuItem;

using Toshi::TClass;
using Toshi::TObject;

class AStartMenuState : public AMenuState
{
    TOSHI_DECLARE_CLASS(AStartMenuState)

public:
    AStartMenuState();
    virtual ~AStartMenuState();

public:
    static void GenerateDebugMenu();

protected:
    virtual void DoMenuCommand(AGUIMenuItem* item);
    virtual void DoMenuChange(AGUIMenuItem* item);

public:
    virtual void OnDeactivate();

protected:
    virtual MenuPosition GetMenuPosition();
    static void __stdcall GenerateDinoDebugList(AGUIMenuItem* menu);

private:
    static bool __stdcall OnLeaveParkResponse(AStartMenuState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event);

    static Toshi::TGUIWidget* ms_pBackgroundMask;

    /* 0x94 */ AGUIMenuItem* m_pLoadGameItem;           // names: strings (the constructor looks the items up)
    /* 0x98 */ AGUIMenuItem* m_pSaveGameItem;
    /* 0x9C */ AGUIMenuItem* m_pLeaveParkItem;
    /* 0xA0 */ AGUIMenuItem* m_pOptionsItem;
    /* 0xA4 */ Toshi::TListener<AStartMenuState, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oLeaveParkListener;     // name: guess
    /* 0xB8 */ Toshi::TListener<AStartMenuState, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oLoadGameListener;     // name: caller (DoMenuCommand)
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();

private:
    static bool __stdcall OnLoadGameResponse(AStartMenuState* menu, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event);
};

#endif
