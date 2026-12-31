// ABuildingParticlesNode (SimJP.exe): one of the particle effects of a building. The name is in the decorated name of
// AUnitBuilding::GetBuildingParticles; the class of its contents is not named anywhere: name guess.
#ifndef ABUILDINGPARTICLES_H
#define ABUILDINGPARTICLES_H
#include "TCString.h"
#include "TNodeList.h"

#include "TVector.h"

class AAvoidanceBeconParticles;
class ALocator;
class AParticles;

// Names of the members: guess (constructor 0x4e3030)
class ABuildingParticles
{
public:
    ABuildingParticles(ALocator* locator);
    ~ABuildingParticles();
    void f4e4660();                              // stops the particles
    void f4e3090(float deltaTime);
    void f4e3380(bool active);
    int f4e5150();                               // the type of the particles
    AAvoidanceBeconParticles* f4e5170();
    const Toshi::TCString* f4e5180();            // the name

private:
    /* 0x00 */ int m_iUpperLimit;
    /* 0x04 */ int m_iLowerLimit;
    /* 0x08 */ int m_iValue;
    /* 0x0C */ int m_iTarget;
    /* 0x10 */ int m_iType;
    /* 0x14 */ int m_iFlags;
    /* 0x18 */ AParticles* m_pParticles;
    /* 0x1C */ Toshi::TVector3 m_oPosition;
    /* 0x28 */ Toshi::TVector3 m_oDirection;
};

class ABuildingParticlesNode : public Toshi::TNodeList<ABuildingParticlesNode>::TNode
{
public:
    /* 0x0C */ ABuildingParticles m_oParticles;
};

#endif
