// AMessagePopup (SimJP.exe): a popup that asks the player to choose a command. Base classes are not declared yet, so the
// leading padding also covers their members.
#ifndef AMESSAGEPOPUP_H
#define AMESSAGEPOPUP_H
#include "AGameDialog.h"
#include "TObject.h"

namespace Toshi
{
class TLString;
}

class AGUICommands
{
public:
    enum eSimJPCommandEnum { };
};

using Toshi::TClass;
using Toshi::TObject;

class AMessagePopup : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AMessagePopup)

public:
    AGUICommands::eSimJPCommandEnum GetCommand();
    void ClearSelection();
    bool WasCommandSelected();
    bool IsShowButtonIcons() const;
    void SetShowButtonIcons(bool show);

protected:
    virtual void UpdateFields();

private:
    /* 0x60 */ unsigned char m_unk60[0x44];
    /* 0xA4 */ bool m_bShowButtonIcons;
    /* 0xA5 */ unsigned char m_unkA5[0x53];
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
};

#endif
