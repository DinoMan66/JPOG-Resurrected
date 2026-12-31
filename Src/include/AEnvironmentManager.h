// AEnvironmentManager (SimJP.exe): the manager of the park environment.
#ifndef AENVIRONMENTMANAGER_H
#define AENVIRONMENTMANAGER_H
#include "TObject.h"
#include "TNodeList.h"
#include "AUnitManager.h"

class AUnit;
class AUnitBuilding;


using Toshi::TClass;
using Toshi::TObject;

class AParticles;

class AEnvironmentManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AEnvironmentManager)

public:
    virtual ~AEnvironmentManager();
    // The score of a block of the terrain; the flags are not known yet.
    struct TerrainScore
    {
        /* 0x00 */ short m_sScore;
        /* 0x02 */ unsigned char m_ucFlags;     // f5c7420 sets them. name: guess

        TerrainScore() : m_sScore(0), m_ucFlags(0) {}
        bool f5c7690();                         // purpose unknown, not exported
        void f5c7420(bool, bool);
    };

    AEnvironmentManager();

public:
    bool Destroy();
    bool Create();

private:
    AUnitBuilding* GetBuildingAtPos(unsigned int x, unsigned int y);

private:
    // 64 particles each. type: caller (destructor)
    /* 0x04 */ AParticles** m_unk04;
    /* 0x08 */ AParticles** m_unk08;
    /* 0x0C */ float m_fButterflyMag;
    /* 0x10 */ float m_fButterflyStartMag;
    /* 0x14 */ float m_fButterflyTargetMag;
    /* 0x18 */ float m_fButterflyBlendTime;
    /* 0x1C */ float m_fButterflyElapsed;
    /* 0x20 */ bool m_bButterflyBlending;

public:
    void SetGlobalButterflyMag(float magnitude, float time);

private:
    unsigned int GetCachePosFromTerrainPos(unsigned int x, unsigned int y);

private:
    /* 0x24 */ int m_iScoreWidth;                // blocks in one row of m_pTerrainScores. name: caller (GetTerrainScore)
    /* 0x28 */ int m_unk28;
    /* 0x2C */ TerrainScore* m_pTerrainScores;
    /* 0x30 */ float m_unk30;
    /* 0x34 */ Toshi::TNodeList<AUnitProxyNode> m_oExcretement;      // name: function (AddExcretement)

public:
    void RecomputeTerrainScore(unsigned int, unsigned int);
    void RecomputeTerrainScore(unsigned int, unsigned int, unsigned int, unsigned int);

public:
    void AddExcretement(AUnit*);

public:
    float GetTerrainScore(unsigned int, unsigned int);

public:
    void RemoveExcretement(AUnit*);

public:
    static const float sm_fOOMaxTerScoreBlockMag;
};

#endif
