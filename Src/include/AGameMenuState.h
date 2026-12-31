// AGameMenuState (SimJP.exe): the menu shown during the game.
#ifndef AGAMEMENUSTATE_H
#define AGAMEMENUSTATE_H
#include "AMenuState.h"
#include "AMessagePopupState.h"

using Toshi::TClass;
using Toshi::TObject;

class ABuildPreviewPopup;

class AGameMenuState : public AMenuState
{
    TOSHI_DECLARE_CLASS(AGameMenuState)

public:
    AGameMenuState();
    AGameMenuState(const Toshi::TPCString& menu);
    virtual ~AGameMenuState();

protected:
    bool ToggleEmergencyMode();
    static bool __stdcall OnEmergencyModeResponse(AGameMenuState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event);
    virtual bool DoMenuPreCommand(AGUIMenuItem* item);
    virtual void DoMenuCommand(AGUIMenuItem* item);
    virtual void DoMenuChange(AGUIMenuItem* item);
    virtual AMenuState::MenuPosition GetMenuPosition();

private:
    /* 0x94 */ ABuildPreviewPopup* m_pBuildPreviewPopup;     // name: caller (the constructor)
    /* 0x98 */ bool m_bCanBuild;                               // name: caller (UpdateStatus)
    /* 0x99 */ unsigned char m_unk99[3];
    /* 0x9C */ Toshi::TListener<AGameMenuState, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oEmergencyModeListener;
    /* 0xB0 */ float m_unkB0;
public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

protected:

private:
    void UpdateStatus(AGUIMenuItem* item);
    bool IsPreviewTypeItem(AGUIMenuItem* item);
};

#endif
