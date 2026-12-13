// AUnitRoadBuilding (SimJP.exe): a building that stands on a road.
#ifndef AUNITROADBUILDING_H
#define AUNITROADBUILDING_H
#include "TObject.h"

class AKinematicsObstructionArray;

using Toshi::TClass;
using Toshi::TObject;

class AUnitRoadBuilding : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitRoadBuilding)

public:
    virtual AKinematicsObstructionArray* GetKinematicsObstructionArray();

protected:
    virtual void DenitialiseUnitSpecific();

private:
    /* 0x04 */ unsigned char m_unk04[0x114];
    /* 0x118 */ AKinematicsObstructionArray* m_pKinematicsObstructions;
};

#endif
