// AHeadOfficeDialogState (SimJP.exe): shows one of the head office dialogs over the park.
#ifndef AHEADOFFICEDIALOGSTATE_H
#define AHEADOFFICEDIALOGSTATE_H
#include "AStateClasses.h"
#include "ADialogClasses.h"

class AHeadOfficeDialogState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(AHeadOfficeDialogState)

public:
    virtual ~AHeadOfficeDialogState();

public:
    AHeadOfficeDialogState(const char* dialogName);
    AHeadOfficeDialogState(const char* dialogName, AHeadOfficeGameEventDialog::EventType type);
    virtual void OnDeactivate();
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();

private:
    /* 0x4C */ Toshi::TArray<const Toshi::TClass*> m_apDialogs;      // name: caller (ChangeDialog)
    /* 0x5C */ AHeadOfficeGameEventDialog::EventType m_eEventType;   // name: caller (OnInsertion)
    /* 0x60 */ Toshi::TListener<AHeadOfficeDialogState, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oLeaveListener;      // name: caller (LeavePark)

protected:
    void ChangeDialog(int step);

public:
    void SetDialog(Toshi::TClass const*);

public:
    void SetupContextButtons(AHeadOfficeGameEventDialog::EventType type);

private:
    void LeavePark();
    static bool __stdcall OnLeaveActionResponse(AHeadOfficeDialogState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event);
};

#endif
