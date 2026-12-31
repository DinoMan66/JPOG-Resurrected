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

// One decal of the border of a territory
namespace Toshi
{
class TTerrainDecal;
}

struct ATerritoryDecal : public Toshi::TNodeList<ATerritoryDecal>::TNode
{
    virtual ~ATerritoryDecal();

    /* 0x10 */ Toshi::TTerrainDecal* m_pDecal;      // name: caller (ATerritoryDecalUpdate::UpdateDecals)
};

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class AUnitTerritory : public Toshi::TObject
{
    friend class ATerritoryDecalUpdate;

    TOSHI_DECLARE_CLASS(AUnitTerritory)

public:
    enum TERRITORY_FACTORS
    {
    };

    // one scored candidate for the territory, kept in m_oFactors sorted by rating (highest first)
    struct ATerritoryFactor : public Toshi::TNodeList<ATerritoryFactor>::TNode
    {
        ~ATerritoryFactor() {}

        /* 0x0C */ TERRITORY_FACTORS m_eFactor;
        /* 0x10 */ Toshi::TVector3 m_oPosition;
        /* 0x1C */ float m_fWeight; // name: guess (the float argument of AddTerritoryFactor)
        /* 0x20 */ float m_fRating;
    };

public:
    AUnitTerritory();

public:
    ~AUnitTerritory();
    Toshi::TNodeList<ATerritoryDecal>& GetDecalsList();
    const float GetTerritoryRadiusSq();
    const float GetTerritoryRadius();
    const Toshi::TVector3& GetTerritoryCentre();
    int GetNumFactors();
    bool AddTerritoryFactor(const Toshi::TCString& name, const Toshi::TVector3* position, const AUnit* source, const AUnit& unit);
    bool AddTerritoryFactor(TERRITORY_FACTORS factor, const Toshi::TVector3& position, float weight, const AUnit& unit);
    void UpdateTerritory();

private:
    void InsertFactorSorted(ATerritoryFactor* factor);
    void UpdateDecal();
    ATerritoryFactor* GetTerritoryFactor(TERRITORY_FACTORS factor);

private:
    float TerritoryFactorRatingSocial(const Toshi::TVector3& position, float radius, const AUnit& unit);

private:
    /* 0x04 */ Toshi::TNodeList<ATerritoryFactor> m_oFactors;
    /* 0x14 */ Toshi::TNodeList<ATerritoryFactor>::TNode m_unk14;
    /* 0x20 */ Toshi::TVector3 m_oCentre;
    /* 0x2C */ float m_fRadius;
    /* 0x30 */ float m_fRadiusSq;
    /* 0x34 */ float m_unk34;                     // one over the square of the radius, 1 for no radius
    /* 0x38 */ float m_fRating;                  // name: string "Rating"
    /* 0x3C */ Toshi::TVector3 m_oDecalCentre; // name: guess (UpdateTerritory copies the centre here after redrawing the decal)
    /* 0x48 */ Toshi::TNodeList<ATerritoryDecal> m_oDecals;

private:
    /* 0x58 */ unsigned char m_ucFlags;             // bit 0: the decal is shown; name: caller (EnableDecal)

public:
    bool Serialise(ASaveData &);
    bool Deserialise(ASaveData& data);

public:
    void EnableDecal(bool);

private:
    float TerritoryFactorRatingFood(Toshi::TVector3 const &, float, AUnit const &);

private:
    bool IsValidPosition(const Toshi::TVector3& position);

public:
    float GetTerritoryRating(const Toshi::TVector3& position);
};

#endif
