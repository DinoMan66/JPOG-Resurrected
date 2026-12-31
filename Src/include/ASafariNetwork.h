// ASafariNetwork (SimJP.exe): the route network of the safari rides.
#ifndef ASAFARINETWORK_H
#define ASAFARINETWORK_H
#include "APathfindingNetwork.h"
#include "TObject.h"
#include "ASafariPath.h"
#include "ASafariPoint.h"
#include "TNodeList.h"
#include "TVector.h"

class ASaveData;

class AZone;
namespace Toshi { class TTerrainDecal; }

using Toshi::TClass;
using Toshi::TObject;

// A piece of track between two points. The original does not name the class: name guess (AddSegment, RemoveAllSegments).
class ASafariSegment : public Toshi::TNodeList<ASafariSegment>::TNode
{
public:
    ~ASafariSegment() {}
    void f61e010();     // removes the decals

    /* 0x0C */ int m_unk0C;
    /* 0x10 */ int m_unk10;
    /* 0x14 */ int m_unk14;
    /* 0x18 */ Toshi::TTerrainDecal* m_apDecals[2];
};

class ASafariNetwork : public APathfindingNetwork
{
    TOSHI_DECLARE_CLASS(ASafariNetwork)

public:
    ASafariNetwork();
    virtual ~ASafariNetwork();

    // One step that the player can take back
    class ASafariUndoNode
        : public Toshi::TNodeList<ASafariUndoNode>::TNode
    {
    public:
        ASafariUndoNode() : m_unk10(0), m_iNumGates(0) {}
        virtual ~ASafariUndoNode();

        /* 0x10 */ int m_unk10;
        /* 0x14 */ Toshi::TVector2 m_oStart;     // names: caller (CreateRoad)
        /* 0x1C */ unsigned int m_uiDirection;
        /* 0x20 */ int m_iNumGates;         // name: caller (AddGateToUndoList)
    };

public:
    void ResetNetwork();
    int GetPathLength();
    int GetIteratorIndex();
    unsigned int GetLastKnownDir();
    virtual void StepRecompute();
    virtual void Draw();
    virtual void Recompute();
    int GetWaypointCount();

private:
    virtual void BuildBaseZone();
    virtual void AddObstacle(AZone& zone);
    virtual void AddObstacle(Toshi::TVector2* points, int count, bool closed);
    void RemoveTrees(Toshi::TVector2& from, Toshi::TVector2& to);
    bool ValidatePoint(Toshi::TVector2& point);
    ASafariPoint* CreateRoadPoint(Toshi::TVector2& point, bool unk);  // meaning of the flag not known yet

private:
    /* 0x08 */ Toshi::TNodeList<ASafariPoint> m_oPoints;
    /* 0x18 */ Toshi::TNodeList<ASafariPoint> m_oFreePoints;            // name: caller (ResetNetwork)
    /* 0x28 */ Toshi::TNodeList<ASafariUndoNode> m_oUndoList;
    /* 0x38 */ Toshi::TNodeList<ASafariUndoNode> m_oFreeUndoNodes;
    /* 0x48 */ Toshi::TNodeList<AGateNode> m_oUndoGates;                // name: caller (AddGateToUndoList)
    /* 0x58 */ Toshi::TNodeList<ASafariSegment> m_oSegments;
    /* 0x68 */ Toshi::TNodeList<ASafariSegment> m_oFreeSegments;
    /* 0x78 */ unsigned int m_uiLastKnownDir;
    /* 0x7C */ Toshi::TNodeList<ASafariPoint>::Iterator m_oCurrentPoint;
    /* 0x80 */ int m_iIteratorIndex;
    /* 0x84 */ bool m_bNetworkComplete;          // name: string "NetworkComplete"
    /* 0x85 */ unsigned char m_unk85[3];
    /* 0x88 */ int m_iPathLength;

public:
    ASafariPoint* GetStartPoint();
    void AddPoint(Toshi::TVector2& point);

public:
    ASafariPoint* GetSafariPoint(int index);
    ASafariPoint* GetSafariPoint(int index, bool& found);

public:
    float GetPathLengthInMeters();

public:
    virtual bool Serialise(ASaveData &);
    virtual bool Deserialise(ASaveData &);

public:
    bool IsNextPointEnd();
    void RemoveRoadDecal(unsigned int, unsigned int);
    bool CanPlaceGate(unsigned int, unsigned int, Toshi::TVector2);

public:
    ASafariPoint * GetNextRoadPoint(bool &);
    ASafariPoint * GetPreviousPoint();
    void RefreshTerrainFlags();
    ASafariPoint * GetCurrentPoint();

private:
    void AddSegment(Toshi::TVector2 &, Toshi::TVector2 &);
    void AddGateToUndoList(Toshi::TVector2 const &);
    void CreateAllSegments();
    void InsertFreeUndoNode(ASafariUndoNode *);
    virtual void RemoveUndoList();

private:
    void RemoveAllSegments();

public:
    bool IsNetworkComplete(Toshi::TVector2, Toshi::TVector2);

private:
    bool CompareAxis(ASafariPoint* first, ASafariPoint* second, bool vertical);

private:
    ASafariNetwork::ASafariUndoNode* GetFreeUndoNode();

public:
    Toshi::TVector2 ModifyNetworkToFitGate(Toshi::TVector2 const&, Toshi::TVector2 const&, AUnit*);

public:
    bool CreateRoad(Toshi::TVector2& from, Toshi::TVector2& to, Toshi::TVector2& end, unsigned int direction, unsigned int flags, bool allowGates);
    ASafariPoint* GetRoadPoint(Toshi::TVector2 point, bool unk);     // meaning of the flag not known yet
};

#endif
