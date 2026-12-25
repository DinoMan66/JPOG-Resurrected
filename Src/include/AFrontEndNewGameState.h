// AFrontEndNewGameState (SimJP.exe): the front end screen for a new game.
#ifndef AFRONTENDNEWGAMESTATE_H
#define AFRONTENDNEWGAMESTATE_H
#include "TObject.h"
#include "AFrontEndDialogState.h"
#include "PGUIItemData.h"

namespace Toshi
{
class TGUIFocusChangeEvent;
}

namespace Toshi
{
class TGUIScreen;
}

class ASimJPTerrainPreview;
class PGUIButton;
class PGUISliderBar;
class PGUIListBox;
namespace Toshi { class TGUIActionEvent; class TGUIValueChangeEvent; class PGUIItemChangeEvent; }

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) AFrontEndNewGameState : public AFrontEndDialogState
{
    TOSHI_DECLARE_CLASS(AFrontEndNewGameState)

public:
    AFrontEndNewGameState(bool unk = false);   // CreateObject passes 0
    virtual ~AFrontEndNewGameState();
    static bool __stdcall OnStartEvent(AFrontEndNewGameState* state, PGUIButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnGenerateEvent(AFrontEndNewGameState* state, PGUIButton* button, Toshi::TGUIActionEvent* event);

public:
    bool HasInitialized();

private:
    /* 0x50 */ int m_unk50;
    /* 0x54 */ int m_unk54;
    /* 0x58 */ unsigned int m_uiSeed;                  // name: caller (SetDefaultGenerationValuesFromCurrent)
    /* 0x5C */ float m_fIslandShape;                // name: caller (OnTerrainParamChange)
    /* 0x60 */ unsigned char m_ucMountains;                 // names: caller (OnMountainParamChange, OnRiverParamChange)
    /* 0x61 */ unsigned char m_ucRiverCount;
    /* 0x62 */ unsigned char m_ucRiverSize;
    /* 0x63 */ unsigned char m_unk63;
    /* 0x64 */ bool m_bUnk64;
    /* 0x65 */ unsigned char m_unk65[0x3];
    /* 0x68 */ int m_unk68;
    /* 0x6C */ int m_unk6C;
    /* 0x70 */ float m_unk70;
    /* 0x74 */ float m_unk74;
    /* 0x78 */ float m_unk78;
    /* 0x7C */ float m_unk7C;
    /* 0x80 */ float m_unk80;
                                    // names of the listeners: caller (OnInsertion connects them)
    /* 0x84 */ Toshi::TListener<AFrontEndNewGameState, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusListener;
    /* 0x98 */ Toshi::TListener<AFrontEndNewGameState, PGUIButton, Toshi::TGUIActionEvent> m_oGenerateListener;
    /* 0xAC */ Toshi::TListener<AFrontEndNewGameState, PGUIButton, Toshi::TGUIActionEvent> m_oStartListener;
    /* 0xC0 */ Toshi::TListener<AFrontEndNewGameState, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oTerrainListener;
    /* 0xD4 */ Toshi::TListener<AFrontEndNewGameState, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oTreeListener;
    /* 0xE8 */ Toshi::TListener<AFrontEndNewGameState, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oRiverListener;
    /* 0xFC */ Toshi::TListener<AFrontEndNewGameState, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oMountainListener;
    /* 0x110 */ Toshi::TListener<AFrontEndNewGameState, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oDifficultyListener;
    /* 0x124 */ int m_unk124;
    /* 0x128 */ int m_unk128;
    /* 0x12C */ bool m_bInitialized;

protected:
    void ShowTrees(bool);

private:
    /* 0x12D */ unsigned char m_unk12D[0x3];
    /* 0x130 */ int m_unk130;
    /* 0x134 */ int m_unk134;
    /* 0x138 */ int m_iRiverValue;                       // names: caller (OnRiverParamChange, OnMountainParamChange)
    /* 0x13C */ int m_iMountainValue;
    /* 0x140 */ float m_unk140;
    /* 0x144 */ ASimJPTerrainPreview* m_pTerrainPreview;
    /* 0x148 */ bool m_bSiteB;

protected:
    void GenTextureFromTerrain(bool);

protected:
    void GenerateTrees();

protected:
    void GenerateTerrain();

public:
    virtual void Render();

public:
    static bool __stdcall OnFocusChange(AFrontEndNewGameState*, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent*);

public:
    void SetSiteB(bool siteB);
public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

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
    virtual void OnDeactivate();

protected:
    void RecalcTreesFromSliderVal(float);
    void SetDefaultGenerationValuesFromCurrent();

public:
    static bool __stdcall OnRiverParamChange(AFrontEndNewGameState *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    static bool __stdcall OnMountainParamChange(AFrontEndNewGameState *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    static bool __stdcall OnTreeParamChange(AFrontEndNewGameState *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);

public:
    static bool __stdcall OnDifficultyParamChange(AFrontEndNewGameState* state, PGUIListBox* list, Toshi::PGUIItemChangeEvent* event);

private:
    class ListItem : public PGUIItemData
    {
    public:
        /* 0x18 */ int m_iValue;
    };

public:
    static bool __stdcall OnTerrainParamChange(AFrontEndNewGameState* state, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event);
};

#endif
