// AUnitRoadBuilding (SimJP.exe): a building that stands on a road.
#ifndef AUNITROADBUILDING_H
#define AUNITROADBUILDING_H
#include "AUnitBuilding.h"

class AKinematicsObstructionArray;

using Toshi::TClass;
using Toshi::TObject;

class AUnitRoadBuilding : public AUnitBuilding
{
    TOSHI_DECLARE_CLASS(AUnitRoadBuilding)

public:
    virtual ~AUnitRoadBuilding();

public:
    AUnitRoadBuilding();

    virtual AKinematicsObstructionArray* GetKinematicsObstructionArray();

protected:
    virtual void DenitialiseUnitSpecific();

private:
    /* 0x118 */ AKinematicsObstructionArray* m_pKinematicsObstructions;
    /* 0x11C */ float m_unk11C;
    /* 0x120 */ int m_unk120;
    /* 0x124 */ bool m_bUnk124;
public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

protected:
    virtual void InitialiseUnitSpecific();

protected:
    virtual void PostBuildingClearRegion(unsigned int, unsigned int, unsigned int, unsigned int);

protected:
    virtual void PlaceFootPrintUIFlags(bool, AUnitBuilding::FacingDirection);
};

#endif
