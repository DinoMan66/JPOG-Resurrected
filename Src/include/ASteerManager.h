// ASteerManager (SimJP.exe): shared settings of the steering system.
#ifndef ASTEERMANAGER_H
#define ASTEERMANAGER_H
#include "ACreatureSteer.h"
#include "TNodeList.h"
#include "TObject.h"
#include "TRandom.h"
#include "TTask.h"
#include "TVector.h"

class APathElement;

class ASteerManager;
extern ASteerManager* g_85008c;

using Toshi::TClass;
using Toshi::TObject;

class ASteerManager : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ASteerManager)

public:
    ASteerManager();
    virtual ~ASteerManager();

public:
    virtual bool OnUpdate(float deltaTime);

public:

public:
    float GetOOLandScale() const;
    float GetLandScale() const;
    unsigned int GetLandSizeZ() const;
    static ASteerManager* GetSteerManager();
    unsigned int GetDebugColor(unsigned char passability);
    void UpdatePathfinding(unsigned int startX, unsigned int startZ, unsigned int endX, unsigned int endZ, bool unk);
    float AStarHeuristic(unsigned short fromX, unsigned short fromZ, unsigned short toX, unsigned short toZ);
    void PFToPos(Toshi::TVector2& position, unsigned int layer, int x, int z) const;

private:
    /* 0x24 */ unsigned int m_uiVisitStamp;
    /* 0x28 */ Toshi::TRandom m_oRandom;
    /* 0xBC */ int m_unkBC[2];
    /* 0xC4 */ int m_unkC4[2];
    /* 0xCC */ int m_unkCC;
    /* 0xD0 */ Toshi::TNodeList<APathElement> m_oFreeElements;       // name: caller (GetPathElement, FreePath)
    /* 0xE0 */ Toshi::TNodeList<APathElement> m_oClosedElements;     // name: caller (AStarCloseAnOpenElement)
    /* 0xF0 */ Toshi::TNodeList<APathElement> m_oPathElements;       // name: caller (PopPathElement)
    /* 0x100 */ unsigned int* m_puiVisited;
    /* 0x104 */ unsigned char* m_apucPassability[2];
    /* 0x10C */ unsigned char* m_unk10C[2];
    /* 0x114 */ int m_iPassabilityWidth;
    /* 0x118 */ int m_iLandSizeZ;
    /* 0x11C */ float m_fLandScale;
    /* 0x120 */ float m_fOOLandScale;

public:
    float GetPassabilityRaw(int cell, unsigned int layer) const;
    __declspec(dllexport) unsigned char GetBytePassabilityRaw(int cell, unsigned int layer) const
    {
        return m_apucPassability[layer][cell];
    }
    unsigned char GetBytePassability(int x, int y, unsigned int layer) const;

protected:
    void NewVisitID();
    void Visit(int node, unsigned int layer);
    int HasVisited(int node, unsigned int layer) const;

public:
    unsigned int GetLandSizeX() const;

public:
    void DiscardPath(Toshi::TNodeList<APathElement>* path);

private:
    // Random points that are reached on foot, 900 for each layer; the second half is for the other kind of ground.
    /* 0x124 */ Toshi::TVector2 m_aaPoints[2][2][900];
    /* 0x71A4 */ int m_aaiNumPoints[2][2][900];
    /* 0xA9E4 */ unsigned char m_unkA9E4[0x1C];
public:
    virtual bool OnCreate();

public:
    virtual bool Initialise();

public:
    bool IsInsideMap(int x, int z) const                       // name: guess
    {
        return x >= 0 && z >= 0 && x < m_iPassabilityWidth && z < m_iLandSizeZ;
    }
    bool IsPassable(Toshi::TVector2 &, unsigned int);
    bool IsPassable(int, int, unsigned int);
    bool IsPassable(int, int, unsigned int, unsigned char);
    bool GetRandomRangePoint(Toshi::TVector2 &, Toshi::TVector3 const &, float, unsigned int, bool);

public:
    bool GetRandomPoint(Toshi::TVector2 &, unsigned int, bool);

protected:
    APathElement * GetPathElement();
    APathElement * PopPathElement();
    void AStarCloseAnOpenElement(APathElement *);
    void FreePath();
};

#endif
