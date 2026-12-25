// AFrontEndScenarioState (SimJP.exe): the front end screen that picks a scenario.
#ifndef AFRONTENDSCENARIOSTATE_H
#define AFRONTENDSCENARIOSTATE_H
#include "AFrontEndDialogState.h"
#include "TObject.h"

extern bool g_84b480;

using Toshi::TClass;
using Toshi::TObject;

class PGUIButton;
class PGUIListBox;

namespace Toshi
{
class PGUIItemChangeEvent;
class TGUIActionEvent;
}

class AFrontEndScenarioState : public AFrontEndDialogState
{
    TOSHI_DECLARE_CLASS(AFrontEndScenarioState)

public:
    AFrontEndScenarioState();
    virtual ~AFrontEndScenarioState();

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) static void SetMissionMode(bool enable)
    {
        g_84b480 = enable;
    }
    virtual void Render();

public:
    virtual void OnDeactivate();

public:
    virtual void OnRemoval();

public:
    virtual bool OnUpdate(float deltaTime);

private:
    static bool __stdcall OnStartEvent(AFrontEndScenarioState* state, PGUIButton* button, Toshi::TGUIActionEvent* event);
    void Start();

    /* 0x50 */ Toshi::TListener<AFrontEndScenarioState, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oMissionChangeListener;   // name: guess
    /* 0x64 */ Toshi::TListener<AFrontEndScenarioState, PGUIButton, Toshi::TGUIActionEvent> m_oStartListener;
    /* 0x78 */ PGUIListBox* m_pMissionList;                 // name: caller (Start looks the selected item's text up)
    /* 0x7C */ int m_unk7C;
    /* 0x80 */ int m_unk80[2];
    /* 0x88 */ int m_unk88;
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

private:
    void UpdatePreview(int mission);
};

#endif
