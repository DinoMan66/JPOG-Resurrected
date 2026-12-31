// APathLayingState (SimJP.exe): the state of laying a path.
#ifndef APATHLAYINGSTATE_H
#define APATHLAYINGSTATE_H
#include "ABlockPath.h"
#include "AScrollingState.h"
#include "TMath.h"
#include "TNodeList.h"
#include "TVector.h"
#include "ARootState.h"
#include "TObject.h"

class AInputMap;
class ARoadPoint;

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi
{
class TTerrainDecal;
}

class __declspec(dllexport) APathLayingState : public AScrollingState
{
    TOSHI_DECLARE_CLASS(APathLayingState)

public:
    APathLayingState(ARoadPoint* roadPoint = 0);
    virtual ~APathLayingState();

private:
    void ResetAddPos();

private:
    // A decal that shows one piece of the path that is being laid
    class ADecalNode : public Toshi::TNodeList<ADecalNode>::TNode
    {
    public:
        ADecalNode() : m_sPosX(static_cast<short>(Toshi::TMath::MAXINT)), m_sPosZ(static_cast<short>(Toshi::TMath::MAXINT)), m_unk10(-1), m_pDecal(0) {}
        ~ADecalNode() {}

        void Reset()
        {
            m_pDecal = 0;
            m_sPosX = static_cast<short>(Toshi::TMath::MAXINT);
            m_sPosZ = static_cast<short>(Toshi::TMath::MAXINT);
        }

        /* 0x0C */ short m_sPosX;
        /* 0x0E */ short m_sPosZ;
        /* 0x10 */ int m_unk10;
        /* 0x14 */ Toshi::TTerrainDecal* m_pDecal;
    };
    enum
    {
        NUM_DECALS = 25
    };

    /* 0x60 */ Toshi::TVector2 m_oCursorPosition;       // names: caller (ProcessCommand lays the path between the two)
    /* 0x68 */ Toshi::TVector2 m_oStartPosition;
    /* 0x70 */ int m_unk70[2];
    /* 0x78 */ ABlockPath m_oPath;
    /* 0xB8 */ short m_sCost;                           // name: caller (ProcessCommand passes it to HaveCost)
    /* 0xBA */ unsigned short m_usFlags;
    /* 0xBC */ Toshi::TNodeList<ADecalNode> m_oDecals;
    /* 0xCC */ Toshi::TNodeList<ADecalNode> m_oFreeDecals;
    /* 0xDC */ ADecalNode* m_pAddPos;
    /* 0xE0 */ bool m_unkE0;                 // the park has no road yet

public:
    virtual void Render();

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const*, AInputMap*);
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
    void DestroyAllPathDecals();

    enum PATHDIR { };
    void AddDecal(float x, float z, PATHDIR direction, const Toshi::TVector3& colour, bool unk);     // the flag is not used
};

#endif
