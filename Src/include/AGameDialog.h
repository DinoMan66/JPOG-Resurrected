// AGameDialog (SimJP.exe): base class of the in-game dialogs.
#ifndef AGAMEDIALOG_H
#define AGAMEDIALOG_H
#include "TObject.h"
#include "AGUISystem.h"

namespace Toshi
{
class TGUIActionEvent;
}

class PGUIButton;

#include "TInputInterface.h"
class AInputMap;
class PGUIDialog;

using Toshi::TClass;
using Toshi::TObject;

class AGameDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGameDialog)

public:
    virtual bool ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map);
    virtual bool OnUpdate(float deltaTime);
    virtual void UpdateFields();
    void ForceUpdateFields();
    int GetVoice();
    AGUIGameHUD::HUDComponents GetHUDComponents() const;
    Toshi::TPCString GetBackgroundPicture() const;
    AGUISystem::DialogLocation GetLocation() const;
    PGUIDialog* GetGUIDialog() const;

protected:
    void SetHUDComponents(AGUIGameHUD::HUDComponents components);
    void SetLocation(AGUISystem::DialogLocation location);
    void UpdateVoiceChoice();

private:
    int ChooseVoice();

private:
    /* 0x04 */ unsigned char m_unk04[0x28];
    /* 0x2C */ PGUIDialog* m_pDialog;
    /* 0x30 */ int m_iVoice;
    /* 0x34 */ unsigned char m_unk34[0x20];
    /* 0x54 */ AGUISystem::DialogLocation m_eLocation;
    /* 0x58 */ AGUIGameHUD::HUDComponents m_eHUDComponents;
    /* 0x5C */ Toshi::TPCString m_oBackgroundPicture;

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnActivate();

public:
    virtual bool Create();

private:
    void SwitchSide();

protected:
    static bool __stdcall OnFlipAction(AGameDialog*, PGUIButton*, Toshi::TGUIActionEvent*);

public:
    virtual ~AGameDialog();
};

#endif
