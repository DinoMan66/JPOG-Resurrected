// Primitives whose test is a function of the game (SimJP.exe).
#ifndef APRIMPLUGINS_H
#define APRIMPLUGINS_H
#include "APrim.h"
#include "ATransform.h"
#include "TObject.h"

class AWallManager;
class AWallUnitNode;

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class APrimPlugin : public APrim
{
    TOSHI_DECLARE_CLASS(APrimPlugin)

public:
    __declspec(dllexport) APrimPlugin() : APrim(PRIMTYPE_PLUGIN) {}
    __declspec(dllexport) APrimPlugin(const APrimPlugin& other) : APrim(other) {}
    __declspec(dllexport) virtual ~APrimPlugin() {}

    // virtual functions in the original vtable order
public:
    virtual void GetBoundingSphere(Toshi::TSphere& sphere) const = 0;
    virtual bool FindIntersect(const ATransform* transform, const APrim* other, const ATransform* otherTransform, APrimIntersectResult* result) const = 0;
    virtual float FindRayIntersect(const ATransform* transform, const Toshi::TVector3& start, const Toshi::TVector3& direction, APrim::RayIntersectList& list, float length, int flags) const = 0;
    virtual bool IsPrimIntersectSupported(APrim const*) const;
};

class __declspec(dllexport) APrimWallManagerPlugin : public APrimPlugin
{
    TOSHI_DECLARE_CLASS(APrimWallManagerPlugin)

public:
    APrimWallManagerPlugin();
    APrimWallManagerPlugin(AWallManager* wallManager);

private:
    int GetWallSize(int wallType) const;

    /* 0x08 */ ATransform m_aoWallTransforms[8];    // one for each direction a wall can have
    /* 0x208 */ AWallManager* m_pWallManager;

public:
    virtual ~APrimWallManagerPlugin();

public:
    virtual void GetBoundingSphere(Toshi::TSphere& sphere) const;

public:
    virtual float FindRayIntersect(const ATransform* transform, const Toshi::TVector3& start, const Toshi::TVector3& direction, APrim::RayIntersectList& list, float length, int flags) const;

public:
    float FindRayIntersect_WallNode(ATransform const*, Toshi::TVector3 const&, Toshi::TVector3 const&, APrim::RayIntersectList&, float, int, AWallUnitNode*&) const;

public:
    virtual bool FindIntersect(ATransform const*, APrim const*, ATransform const*, APrimIntersectResult*) const;
};

#endif
