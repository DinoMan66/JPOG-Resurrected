// APathfindingNetwork (SimJP.exe): one path finding network.
#ifndef APATHFINDINGNETWORK_H
#define APATHFINDINGNETWORK_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class APathfindingNetwork : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APathfindingNetwork)

public:
    void SetParent(APathfindingNetwork* parent);
    APathfindingNetwork* GetParent();

private:
    /* 0x04 */ APathfindingNetwork* m_pParent;

public:
    virtual ~APathfindingNetwork();
};

#endif
