// ARoadNetwork (SimJP.exe): the roads of the park.
#ifndef AROADNETWORK_H
#define AROADNETWORK_H
#include "APathfindingNetwork.h"
#include "TArray.h"
#include "TObject.h"
#include "TVector.h"
#include "TCString.h"
#include "TNodeList.h"

namespace Toshi
{
class TPlane;
class TTerrainSection;
}

class AZone;
#include "ARoadAddonType.h"
class AUnitFactoryUnitType;
class ARoadPoint;
class ASimJPTerrain;
class ASaveData;
class ARoadNetwork;


using Toshi::TClass;
using Toshi::TObject;

class ARoadNetwork : public APathfindingNetwork
{
    TOSHI_DECLARE_CLASS(ARoadNetwork)

public:
    ARoadNetwork();
    virtual ~ARoadNetwork();

public:
    virtual void StepRecompute();
    virtual void Recompute();
    __declspec(dllexport) ARoadAddonType* GetRoadAddonType(int index)
    {
        return m_apAddonTypes[index];
    }
    __declspec(dllexport) static AUnitFactoryUnitType* GetUnitTypeForRoad()
    {
        return sm_pRoadUnitType;
    }
    static ARoadNetwork* GetRoadNetwork();
    void SerialiseRoadPointPtr(ASaveData& data, const ARoadPoint* roadPoint);
    void DeserialiseRoadPointPtr(ASaveData& data, ARoadPoint*& roadPoint);

private:
    void LoadAddonNames();
public:
    void DestroyRoads();
private:
    virtual void BuildBaseZone();
    virtual void AddObstacle(AZone& zone);
    virtual void AddObstacle(Toshi::TVector2* points, int count, bool closed);

private:
    // Inline helper: RemoveRoadPoint and GetRoadPoint compute the same square. name: guess
    Toshi::TNodeList<ARoadPoint>& GetGridSquare(int x, int z) const
    {
        return m_pGrid[(x >> m_iGridShift) + (z >> m_iGridShift) * m_uiGridSize];
    }

private:
    /* 0x08 */ Toshi::TNodeList<ARoadPoint>* m_pGrid;          // the points of each square of the terrain
    /* 0x0C */ int m_iGridShift;
    /* 0x10 */ unsigned int m_uiGridSize;
    /* 0x14 */ Toshi::TNodeList<ARoadPoint> m_oLooseRoadPoints;        // name: guess (the points that are in no square)
    /* 0x24 */ ASimJPTerrain* m_pTerrain;
    /* 0x28 */ float m_unk28;
    /* 0x2C */ float m_unk2C;
    /* 0x30 */ Toshi::TArray<ARoadAddonType*> m_apAddonTypes;

private:
    /* 0x40 */ int m_iCurrentSquare;           // where ProcessUnknowns goes on; names: caller (ProcessUnknowns)
    /* 0x44 */ ARoadPoint* m_pCurrentPoint;    // 0 at the start of a square

    static AUnitFactoryUnitType* sm_pRoadUnitType;
public:
    virtual void Draw();

public:
    virtual bool Create();

public:
    int GetRoadAddonTypeIndexForModel(Toshi::TCString);

public:
    int GetBinRoadAddonIndex();
    int GetBenchRoadAddonIndex();

public:
    ARoadPoint * GetRoadPoint(Toshi::TVector3 const &) const;
    ARoadPoint * GetRoadPoint(Toshi::TVector2 const &) const;
    ARoadPoint * CreateRoadPoint(Toshi::TVector2 const &, bool);
    ARoadPoint * GetRoadPoint(int, int) const;

private:
    void ProcessUnknowns(int);

public:
    int GetRoadCount();
    void AddRoadSegment(Toshi::TVector2 const &, Toshi::TVector2 const &, bool);
    void AddRoadSegment(ARoadPoint &, ARoadPoint &, bool);
    void PostDeserialise();
    void RemoveRoadPoint(ARoadPoint *);
    void SafeDestroyRoads();
    static bool __stdcall AreUnderRoadLimit();

public:
    void Render(Toshi::TPlane *, unsigned int, Toshi::TTerrainSection *);
    bool ConnectRoadPointToNeighbours(ARoadPoint *);

public:
    ARoadPoint * GetClosestRoadPoint(Toshi::TVector3 const &, float) const;

public:
    bool Serialise(ASaveData &);
    void PreSerialise();

public:
    void CreateRoad(const Toshi::TVector2& start, const Toshi::TVector2& end);

public:
    int GetRandomRoadAddonTypeIndexForStyle(ARoadAddonType::PositionStyle);
};

#endif
