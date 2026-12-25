// AMessagePopupState (SimJP.exe): the state that shows a message popup and reports the chosen command.
#ifndef AMESSAGEPOPUPSTATE_H
#define AMESSAGEPOPUPSTATE_H
#include "AModalDialogState.h"
#include "AGUICommands.h"
#include "TLString.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AMessagePopupState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(AMessagePopupState)

public:
    // The button that the player chose
    struct ResponseEvent
    {
        AGUICommands::eSimJPCommandEnum m_eCommand;
    };

public:
    AMessagePopupState(const Toshi::TLString& heading, const Toshi::TLString& message, AGUICommands::eSimJPCommandEnum defaultCommand,
        bool pauseGame, AGUICommands::eSimJPCommandEnum command1, AGUICommands::eSimJPCommandEnum command2,
        AGUICommands::eSimJPCommandEnum command3, AGUICommands::eSimJPCommandEnum command4, bool flag, float timeOut);
    AMessagePopupState(const Toshi::TLString& heading, const Toshi::TLString& message, bool pauseGame, const Toshi::TClass* dialogClass,
        AGUICommands::eSimJPCommandEnum command1, AGUICommands::eSimJPCommandEnum command2,
        AGUICommands::eSimJPCommandEnum command3, AGUICommands::eSimJPCommandEnum command4, bool flag, float timeOut);
    AMessagePopupState(const Toshi::TLString& heading, const Toshi::TLString& message, bool pauseGame,
        AGUICommands::eSimJPCommandEnum command1, AGUICommands::eSimJPCommandEnum command2,
        AGUICommands::eSimJPCommandEnum command3, AGUICommands::eSimJPCommandEnum command4, bool flag, float timeOut);
    virtual void OnSelection(AGUICommands::eSimJPCommandEnum command);
    virtual void OnDeactivate();

protected:
    void SetMessage(Toshi::TLString const&);

protected:
    void SetHeading(Toshi::TLString const&);

public:
    virtual ~AMessagePopupState();
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnRemoval();

public:
    virtual void OnActivate();

public:
    // 0x4C, name: caller (AVisRideComponent::ConfirmUnitPurchase)
    Toshi::TEmitter<AMessagePopupState, ResponseEvent> m_oResponseEmitter;
    /* 0x58 */ bool m_bCloseOnSelection;                    // name: caller (OnSelection)
    /* 0x5C */ AGUICommands::eSimJPCommandEnum m_aeContextCommands[4];
    /* 0x6C */ PGUIDialog* m_pBackgroundMask;               // name: string "BackgroundMask"
    /* 0x70 */ float m_fTimeOut;                            // name: guess (OnUpdate)
    /* 0x74 */ bool m_unk74;
};

#endif
