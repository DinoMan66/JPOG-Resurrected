// AInteriorNetworkData (SimJP.exe): the path data of one interior network.
#ifndef AINTERIORNETWORKDATA_H
#define AINTERIORNETWORKDATA_H
#include "AInteriorNetworkNames.h"
#include "AUnitStaticData.h"
#include "TObject.h"

class AInteriorPathData;

using Toshi::TClass;
using Toshi::TObject;

class AInteriorNetworkData : public AUnitStaticData
{
    TOSHI_DECLARE_CLASS(AInteriorNetworkData)

public:
    AInteriorNetworkData();
    virtual ~AInteriorNetworkData();

public:
    void Create(class AUnitBuilding& building, int network, const class PProperties* properties);
    int GetNumPaths();
    AInteriorPathData* GetPathData(int path);
    int GetNetworkNumber() const;

private:
    /* 0x04 */ AInteriorPathData** m_ppPathData;
    /* 0x08 */ int m_iNumPaths;
    /* 0x0C */ int m_iNetworkNumber;
    /* 0x10 */ AInteriorNetworkNames::NetworkTypes m_eNetworkType;

public:
    AInteriorNetworkNames::NetworkTypes GetNetworkType() const;
};

#endif
