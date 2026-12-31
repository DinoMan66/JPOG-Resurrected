// AFloraPlacementState (SimJP.exe): the state in which the player plants trees.
#ifndef AFLORAPLACEMENTSTATE_H
#define AFLORAPLACEMENTSTATE_H
#include "AScrollingState.h"
#include "AGameState.h"
#include "TObject.h"

extern bool g_84e550;

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi
{
class TTerrainDecal;
}

class __declspec(dllexport) AFloraPlacementState : public AScrollingState
{
    friend class AGameController;
    TOSHI_DECLARE_CLASS(AFloraPlacementState)

public:
    AFloraPlacementState(bool unk = false);   // CreateObject passes 0

public:
    static void ResetPlacedFlag();

public:
    static bool __stdcall TreesPlaced();

public:
    virtual void OnRemoval();
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);

private:
public:
    static void __stdcall PlayTreePlacementSound(const Toshi::TVector3& position);
private:
public:
    static void __stdcall PlayTreeRemovalSound(const Toshi::TVector3& position);
private:

    void UpdateCursor();
    void UpdateContextButtons();
    bool PlaceFlora(AGUICommands::eSimJPCommandEnum command);
    void RefreshSteerManager(unsigned int x, unsigned int z);
    bool PayForTree(int cost);

    enum TREETYPE
    {
        TREETYPE_PALEO,                         // names: caller (PlaceFlora: the commands of the two buttons)
        TREETYPE_MODERN
    };
    void PlaceTrees(unsigned int x, unsigned int z, TREETYPE type);

    static bool sm_bPaleo;

    /* 0x60 */ Toshi::TVector2 m_oPosition;             // name: caller (OnUpdate)
    /* 0x68 */ Toshi::TTerrainDecal* m_apDecals[3][3];  // name: caller (OnDeactivate destroys them)
    /* 0x8C */ int m_aiUnk8C[3][3];
    /* 0xB0 */ int m_aiUnkB0[3][3];
    /* 0xD4 */ int m_iBrushSize;                 // name: guess (1 to 3; ProcessInput changes it)
    /* 0xD8 */ Toshi::TLString m_strUnkD8;
    /* 0xDC */ Toshi::TLString m_strUnkDC;

public:
    virtual ~AFloraPlacementState();

private:
public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

private:
    static bool sm_TreesPlaced;

};

#endif
