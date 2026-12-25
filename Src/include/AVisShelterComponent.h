// AVisShelterComponent (SimJP.exe): the part of a shelter that protects visitors.
#ifndef AVISSHELTERCOMPONENT_H
#define AVISSHELTERCOMPONENT_H
#include "AVisComponent.h"
#include "AVisitorInterface.h"

using Toshi::TClass;
using Toshi::TObject;

class AVisShelterComponent : public AVisComponent
{
    TOSHI_DECLARE_CLASS(AVisShelterComponent)

public:
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;
    virtual void VisitorAtBuildingEffect(AVisitorInterface* visitor);

public:
    virtual float GetPathExitDelay(const AUnit& unit, int pathIndex);

public:
    AVisShelterComponent();
    virtual ~AVisShelterComponent();
public:
    virtual bool IsPathExitUnlocked(AUnit const &, int);

public:
    virtual void UnitExitedPath(AUnit &, int);

public:
    virtual void AffectTemptation(AVisitorTemptation &);
};

#endif
