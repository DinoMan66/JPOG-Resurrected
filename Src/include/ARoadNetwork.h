// ARoadNetwork (SimJP.exe): the roads of the park.
#ifndef AROADNETWORK_H
#define AROADNETWORK_H
#include "TObject.h"
#include "TVector.h"

class AZone;
class ARoadAddonType;
class AUnitFactoryUnitType;
class ARoadNetwork;

extern AUnitFactoryUnitType* g_850830;
extern ARoadNetwork* g_850058;

using Toshi::TClass;
using Toshi::TObject;

class ARoadNetwork : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadNetwork)

public:
    virtual void StepRecompute();
    virtual void Recompute();
    ARoadAddonType* GetRoadAddonType(int index);
    static AUnitFactoryUnitType* GetUnitTypeForRoad();
    static ARoadNetwork* GetRoadNetwork();

private:
    virtual void BuildBaseZone();
    virtual void AddObstacle(AZone& zone);
    virtual void AddObstacle(Toshi::TVector2* points, int count, bool closed);

private:
    /* 0x04 */ unsigned char m_unk04[0x38];
    /* 0x3C */ ARoadAddonType** m_apAddonTypes;
};

#endif
