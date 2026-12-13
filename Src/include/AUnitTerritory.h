// AUnitTerritory (SimJP.exe): the ground a dinosaur regards as its own.
#ifndef AUNITTERRITORY_H
#define AUNITTERRITORY_H
#include "TObject.h"
#include "TNodeList.h"
#include "TVector.h"

namespace Toshi
{
class TCString;
}
class AUnit;
struct ATerritoryDecal;

using Toshi::TClass;
using Toshi::TObject;

class AUnitTerritory : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitTerritory)

public:
    ~AUnitTerritory();
    Toshi::TNodeList<ATerritoryDecal>& GetDecalsList();
    const float GetTerritoryRadiusSq();
    const float GetTerritoryRadius();
    const Toshi::TVector3& GetTerritoryCentre();
    int GetNumFactors();
    bool AddTerritoryFactor(const Toshi::TCString& name, const Toshi::TVector3* position, const AUnit* source, const AUnit& unit);

private:
    float TerritoryFactorRatingSocial(const Toshi::TVector3& position, float radius, const AUnit& unit);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ int m_iNumFactors;
    /* 0x14 */ unsigned char m_unk14[0xC];
    /* 0x20 */ Toshi::TVector3 m_oCentre;
    /* 0x2C */ float m_fRadius;
    /* 0x30 */ float m_fRadiusSq;
    /* 0x34 */ unsigned char m_unk34[0x14];
    /* 0x48 */ Toshi::TNodeList<ATerritoryDecal> m_oDecals;
};

#endif
