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

// A line along the edge of an obstacle, in world units.
struct ASteerLine
{
    // Each makes the line of one square; ComputeLineDatabase lengthens it. names: address
    static void __stdcall f492f60(ASteerLine* line, int x, int z, float scale);
    static void __stdcall f492f90(ASteerLine* line, int x, int z, float scale);
    static void __stdcall f492fc0(ASteerLine* line, int x, int z, float scale);
    static void __stdcall f492ff0(ASteerLine* line, int x, int z, float scale);
    static void __stdcall f493040(ASteerLine* line, int x, int z, float scale);

    /* 0x00 */ Toshi::TVector2 m_oStart;            // names: guess (ComputeLineDatabase moves m_oEnd)
    /* 0x08 */ Toshi::TVector2 m_oEnd;
    /* 0x10 */ bool m_unk10;
};

class ASteerManager : public Toshi::TTask
{
    friend class ACreatureSteer;

    TOSHI_DECLARE_CLASS(ASteerManager)

public:
    void SaveRegionsAsPPM(const Toshi::TCString& fileName, unsigned int layer);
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
    void ComputeLineDatabase(ASteerLine lines[], unsigned int layer, int startX, int startZ, int endX, int endZ, int& numLines, int& numRowLines,
                             int& numColumnLines);

private:
    /* 0x24 */ unsigned int m_uiVisitStamp;
    /* 0x28 */ Toshi::TRandom m_oRandom;
    /* 0xBC */ int m_unkBC[2];
    /* 0xC4 */ int m_unkC4[2];
    /* 0xCC */ APathElement* m_pElements;                                 // name: guess (all elements; the lists hold them)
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
    // The nearest square of the land when the position is outside. name: guess (ComputeLineDatabase)
    int GetClampedPassability(unsigned int layer, unsigned int x, unsigned int z) const
    {
        unsigned int width = m_iPassabilityWidth;
        if (x >= width)
        {
            x = width - 1;
        }
        unsigned int height = m_iLandSizeZ;
        if (z >= height)
        {
            z = height - 1;
        }
        return m_apucPassability[layer][x + z * width];
    }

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
