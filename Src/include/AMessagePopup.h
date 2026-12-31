// AMessagePopup (SimJP.exe): a popup that asks the player to choose a command. Base classes are not declared yet, so the
// leading padding also covers their members.
#ifndef AMESSAGEPOPUP_H
#define AMESSAGEPOPUP_H
#include "AGameDialog.h"
#include "TObject.h"
#include "AGUICommands.h"

namespace Toshi
{
class TLString;
}


using Toshi::TClass;
using Toshi::TObject;

class AMessagePopup : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AMessagePopup)

public:
    AMessagePopup();
    AMessagePopup(const char* name);

private:
    void Initialise();

public:
    void SetButtonCommands(AGUICommands::eSimJPCommandEnum command1, AGUICommands::eSimJPCommandEnum command2,
        AGUICommands::eSimJPCommandEnum command3, AGUICommands::eSimJPCommandEnum command4);
    void SetDefaultCommand(AGUICommands::eSimJPCommandEnum command);
    virtual bool OnActivate();

public:
    AGUICommands::eSimJPCommandEnum GetCommand();
    void ClearSelection();
    bool WasCommandSelected();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsShowButtonIcons() const
    {
        return m_bShowButtonIcons;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetShowButtonIcons(bool show)
    {
        m_bShowButtonIcons = show;
    }

protected:
    virtual void UpdateFields();

private:
    friend class ATutorialPopup;
    /* 0x64 */ Toshi::TGUIWidget* m_pHeading;
    /* 0x68 */ Toshi::TGUIWidget* m_pMessage;
    /* 0x6C */ Toshi::TGUIWidget* m_apButtons[4];
    /* 0x7C */ Toshi::TGUITextureSection* m_apButtonIcons[4];    // name: caller (SetButtonCommands)
    /* 0x8C */ Toshi::TGUIWidget* m_pButtonBox;           // name: string (Initialise)
    /* 0x90 */ AGUICommands::eSimJPCommandEnum m_aeCommands[4];     // the command of each button
    /* 0xA0 */ int m_iResponseCommand;
    /* 0xA4 */ bool m_bShowButtonIcons;
    /* 0xA5 */ unsigned char m_unkA5[3];
    /* 0xA8 */ Toshi::TListener<AMessagePopup, PGUIButton, Toshi::TGUIActionEvent> m_aoButtonListeners[4];
    /* 0xF8 */ AGUICommands::eSimJPCommandEnum m_eCommand;

public:
    virtual bool OnUpdate(float deltaTime);

public:
    virtual bool OnDeactivate();

public:
    void SetMessage(Toshi::TLString const&);

public:
    void SetHeading(Toshi::TLString const&);

public:
    virtual ~AMessagePopup();

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);

protected:
    static bool __stdcall OnButtonEvent(AMessagePopup*, PGUIButton*, Toshi::TGUIActionEvent*);
};

#endif
