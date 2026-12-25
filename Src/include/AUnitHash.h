// AUnitHash (SimJP.exe): a grid of units for finding neighbours.
#ifndef AUNITHASH_H
#define AUNITHASH_H
#include "TNodeList.h"
#include "TObject.h"
#include "TVector.h"

class AUnit;

// One hit of the hash queries.
class AProxUnit
{
public:
    /* 0x00 */ AUnit* m_pUnit;      // name: caller (ASecurityCameraComponent::UpdateVisitorSecurity)
    /* 0x04 */ float m_unk04;
};

namespace Toshi
{
class TTask;
}

using Toshi::TClass;
using Toshi::TObject;

class AUnitManager;

// A unit in one cell of the grid; a unit that covers several cells has a chain of them.
class AUnitHashRef : public Toshi::TNodeList<AUnitHashRef>::TNode
{
public:
    AUnitHashRef(AUnit& unit, AUnitHashRef* next) : m_pUnit(&unit), m_pNextRef(next) {}
    ~AUnitHashRef() {}

    /* 0x0C */ AUnit* m_pUnit;
    /* 0x10 */ AUnitHashRef* m_pNextRef;    // the unit's next cell
};

class AUnitHash : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitHash)

public:
    AUnitHash();
    virtual ~AUnitHash();

public:
    void Create(AUnitManager& unitManager, float width, float height, int numCellsX, int numCellsY);
    AUnitHashRef* CreateHashUnitRef(AUnit& unit, AUnitHashRef* next);
    const unsigned int UpdateTimeStamp();
    const unsigned int GetTimeStamp() const;
    const int HashMapY(int value);
    const int HashMapX(int value);
    void UnitRelease(AUnit& unit);
    AUnitHashRef* UnitHash(AUnit& unit, bool exception);
    AProxUnit* VicinityHashCompare(const Toshi::TVector3& position, float radius, unsigned int& index, bool all, unsigned int flags, const bool explicitSearch, bool(__stdcall* filter)(AUnit*));
    AProxUnit* UnitHashCompare(AUnit& unit, unsigned int& index, bool all, unsigned int flags, bool(__stdcall* filter)(AUnit*));

private:
    bool UnitHashCompareUnit(AUnit* unit, const Toshi::TVector3& position, float radius, bool all, unsigned int& index, unsigned int flags);
    void UnitHashCompareExplicit(const Toshi::TVector3& position, float radius, unsigned int& index, bool all, unsigned int flags,
                                 bool(__stdcall* filter)(AUnit*));
    void UnitHashCompareExplicitR(Toshi::TTask* task);

public:
    static bool __stdcall AllUnitsValid(AUnit* unit);

private:
    enum
    {
        NUM_CELLS_X = 64,
        NUM_CELLS_Y = 64,
        MAX_PROX_UNITS = 500
    };

    // The arguments of the running UnitHashCompareExplicit
    /* 0x04 */ unsigned int* m_puiIndex;
    /* 0x08 */ bool m_bAll;
    /* 0x0C */ unsigned int m_uiFlags;
    /* 0x10 */ Toshi::TVector3 m_oPosition;
    /* 0x1C */ float m_fRadius;
    /* 0x20 */ bool m_bFull;                // the result array has no room left
    /* 0x24 */ AUnitManager* m_pUnitManager;
    /* 0x28 */ Toshi::TNodeList<AUnitHashRef> m_oFreeRefs;
    /* 0x38 */ Toshi::TNodeList<AUnitHashRef> m_oExceptionRefs;     // name: guess (units that are in no cell)
    /* 0x48 */ float m_fWidth;
    /* 0x4C */ float m_fHeight;
    /* 0x50 */ int m_iNumCellsX;
    /* 0x54 */ int m_iNumCellsY;
    /* 0x58 */ float m_fCellWidth;
    /* 0x5C */ float m_fCellHeight;
    /* 0x60 */ float m_fInvCellWidth;
    /* 0x64 */ float m_fInvCellHeight;
    /* 0x68 */ Toshi::TNodeList<AUnitHashRef> m_aoCells[NUM_CELLS_X * NUM_CELLS_Y];
    /* 0x10068 */ AProxUnit m_aoProxUnits[MAX_PROX_UNITS];

    static unsigned int m_uCurrentTimeStamp;
};

#endif
