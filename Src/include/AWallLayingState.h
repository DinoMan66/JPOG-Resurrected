// AWallLayingState (SimJP.exe): the state in which the player lays walls and fences.
#ifndef AWALLLAYINGSTATE_H
#define AWALLLAYINGSTATE_H
#include "AWallBlockPath.h"
#include "AWallManager.h"
#include "AScrollingState.h"
#include "AGameState.h"
#include "TObject.h"
#include "TVector.h"
#include "TNodeList.h"

using Toshi::TClass;
using Toshi::TObject;

class AAnimatableObject;
class AWallUnitNode;

namespace Toshi
{
class TResource;
}

class AWallLayingState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(AWallLayingState)

public:
    AWallLayingState(AWallManager::WALLSIZE size, AWallUnitNode* post);
    virtual ~AWallLayingState();
    virtual void Render();

private:
    void DrawCost(int x, int y);
    void GetCurSelectedAddonNode();

public:
    virtual void OnRemoval();
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

private:
    void DestroyWall();

private:
    void GetCurSelectedWallNode();

private:
    /* 0x60 */ Toshi::TVector3 m_oPosition;              // names: caller (ProcessCommand)
    /* 0x6C */ Toshi::TVector3 m_oStartPosition;
    /* 0x78 */ bool m_bLaying;
    /* 0x7C */ AWallBlockPath m_oPath;                    // name: guess (type: the destructor)
    /* 0xCC */ float m_fWallHeight;                      // name: guess (the last argument of CreateWall)
    /* 0xD0 */ bool m_bWallVisible;                  // names: guess (UpdateStatus)
    /* 0xD1 */ bool m_bCanAfford;
    /* 0xD2 */ bool m_bTargetMoved;                      // name: caller (GetCurSelectedWallNode)
    /* 0xD3 */ bool m_bTooManyWalls;                 // name: caller (UpdateStatus compares with m_iNumWallsAllowed)
    /* 0xD4 */ bool m_bUnkD4;
    /* 0xD5 */ bool m_unkD5;                         // the wall cannot be built there; ProcessCommand shows the text 0x1467
    /* 0xD6 */ unsigned char m_unkD6[0xA];
    /* 0xE0 */ Toshi::TLString m_oCostText;                 // name: caller (SetMoneyPreview, OnActivate)
    /* 0xE4 */ unsigned char m_unkE4[4];
    /* 0xE8 */ int m_iCost;                              // name: caller (ProcessCommand passes it to HaveCost)
    /* 0xEC */ int m_iNumNewWalls;                  // name: caller (UpdateStatus)
    /* 0xF0 */ int m_unkF0[2];
    /* 0xF8 */ int m_eWallSize;                          // name: function CreateWall
    /* 0xFC */ Toshi::TVector3 m_oTarget;                // name: caller (GetCurSelectedWallNode)
    /* 0x108 */ AWallUnitNode* m_pSelectedWall;
    /* 0x10C */ int m_unk10C;
    /* 0x110 */ int m_iTargetX;
    /* 0x114 */ int m_iTargetZ;

public:
    class ACursorNode : public Toshi::TNodeList<ACursorNode>::TNode
    {
    public:
        /* 0x0C */ AAnimatableObject* m_pObject;
    };

private:
    void HideCursors();
    void GetStartPoint();

    // The models that show the wall being laid, in three kinds. names: guess (HideCursors gives the used ones back)
    /* 0x118 */ Toshi::TNodeList<ACursorNode> m_oFreeCursors1;
    /* 0x128 */ Toshi::TNodeList<ACursorNode> m_oFreeCursors2;
    /* 0x138 */ Toshi::TNodeList<ACursorNode> m_oFreeCursors3;
    /* 0x148 */ Toshi::TNodeList<ACursorNode> m_oUsedCursors1;
    /* 0x158 */ Toshi::TNodeList<ACursorNode> m_oUsedCursors2;
    /* 0x168 */ Toshi::TNodeList<ACursorNode> m_oUsedCursors3;

private:
    void SetAllLightingNodes(Toshi::TNodeList<ACursorNode>& nodes, Toshi::TResource* lightingNode);

private:
    void UpdateStatus();

private:
    void CalcCosts(bool force);
};

#endif
