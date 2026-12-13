// AEnvironmentManager (SimJP.exe): the manager of the park environment.
#ifndef AENVIRONMENTMANAGER_H
#define AENVIRONMENTMANAGER_H
#include "TObject.h"

class AUnitBuilding;

using Toshi::TClass;
using Toshi::TObject;

class AEnvironmentManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AEnvironmentManager)

public:
    bool Destroy();

private:
    AUnitBuilding* GetBuildingAtPos(unsigned int x, unsigned int y);

private:
    /* 0x04 */ unsigned char m_unk04[0x8];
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
};

#endif
