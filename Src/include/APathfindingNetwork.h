// APathfindingNetwork (SimJP.exe): one path finding network.
#ifndef APATHFINDINGNETWORK_H
#define APATHFINDINGNETWORK_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AZone;

namespace Toshi
{
class TVector2;
}

class __declspec(dllexport) APathfindingNetwork : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APathfindingNetwork)

public:
    APathfindingNetwork();
    void SetParent(APathfindingNetwork* parent);
    APathfindingNetwork* GetParent();

private:
    /* 0x04 */ APathfindingNetwork* m_pParent;

public:
    virtual ~APathfindingNetwork();
    // vtable slots 3 to 8, pure here (names: the overrides of ARoadNetwork and ASafariNetwork)
    virtual void Recompute() = 0;
    virtual void Draw() = 0;
    virtual void StepRecompute() = 0;

private:
    virtual void AddObstacle(Toshi::TVector2* points, int count, bool closed) = 0;
    virtual void AddObstacle(AZone& zone) = 0;
    virtual void BuildBaseZone() = 0;
};

#endif
