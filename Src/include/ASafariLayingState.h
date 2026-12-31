// ASafariLayingState (SimJP.exe): the state in which the player lays the safari route.
#ifndef ASAFARILAYINGSTATE_H
#define ASAFARILAYINGSTATE_H
#include "AScrollingState.h"
#include "TObject.h"
#include "TNodeList.h"
#include "ASafariPath.h"

using Toshi::TClass;
using Toshi::TObject;

class APositionArrow;
class ASafariNetwork;
namespace Toshi
{
class TTerrainDecal;
}

class ASafariLayingState : public AScrollingState
{
public:
    virtual void Render();

private:
    void RenderGarageEntryHelper();

    TOSHI_DECLARE_CLASS(ASafariLayingState)

public:
    virtual ~ASafariLayingState();

private:
    void RemoveFlag(unsigned char flag);
    void SetFlag(unsigned char flag);
    void AllocateDecals();
    void AddDecal(Toshi::TVector2& position, const Toshi::TVector3& colour);

private:
    // A decal on the terrain
    class ADecalNode : public Toshi::TNodeList<ADecalNode>::TNode
    {
    public:
        ~ADecalNode() {}

        /* 0x0C */ int m_unk0C;
        /* 0x10 */ Toshi::TTerrainDecal* m_pDecal;
    };
    // What the route costs up to one of its corners
    class ACostNode : public Toshi::TNodeList<ACostNode>::TNode
    {
    public:
        ACostNode()
        {
            m_unk14 = 0.0f;
            m_unk10 = 0.0f;
        }
        virtual ~ACostNode() {}

        /* 0x10 */ float m_unk10;
        /* 0x14 */ float m_unk14;
    };

    /* 0x60 */ ASafariNetwork* m_pNetwork;                       // names: caller (OnRemoval)
    /* 0x64 */ unsigned char m_ucFlags;
    /* 0x65 */ unsigned char m_unk65[0xB];
    /* 0x70 */ Toshi::TVector2 m_oGarageEntry;                   // name: function RenderGarageEntryHelper
    /* 0x78 */ unsigned char m_unk78[0x8];
    /* 0x80 */ Toshi::TVector2 m_oStart;
    /* 0x88 */ Toshi::TVector2 m_oEnd;
    /* 0x90 */ unsigned char m_unk90[0x14];
    /* 0xA4 */ ASafariPath m_oPath;
    /* 0x160 */ float m_unk160;
    /* 0x164 */ float m_unk164;
    /* 0x168 */ unsigned char m_unk168[0x10];
    /* 0x178 */ Toshi::TNodeList<ADecalNode> m_oDecals;          // names: caller (DestroyDecals, MoveDecalsToEmptyList)
    /* 0x188 */ Toshi::TNodeList<ADecalNode> m_oFreeDecals;
    /* 0x198 */ bool m_unk198;
    /* 0x199 */ bool m_unk199;
    /* 0x19A */ unsigned char m_unk19A[2];
    /* 0x19C */ Toshi::TNodeList<ACostNode> m_oCosts;            // names: caller (AllocateCostStack, CostListPush)
    /* 0x1AC */ ACostNode* m_pCurrentCost;
    /* 0x1B0 */ ACostNode* m_pShownCost;                         // name: guess
    /* 0x1B4 */ bool m_unk1B4;
    /* 0x1B5 */ unsigned char m_unk1B5[3];
    /* 0x1B8 */ APositionArrow* m_pArrow;                        // name: caller (Init)

    ASafariLayingState();

public:
    ASafariLayingState(ASafariNetwork* network, Toshi::TVector2& start, Toshi::TVector2& end, unsigned int& direction);

private:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsFlag(unsigned char flag)
    {
        return (m_ucFlags & flag) == flag;
    }

private:
    class AWallUnitNode* GetWall(unsigned int x, unsigned int y);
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

private:
    AWallUnitNode * WallToGate(AWallUnitNode *);

private:
    void Init();
    void DestroyDecals();
    void MoveDecalsToEmptyList();
    void CostListPush();
    void CostListPop();
    void AllocateCostStack();

public:
    float ComputePathLength();
};

#endif
