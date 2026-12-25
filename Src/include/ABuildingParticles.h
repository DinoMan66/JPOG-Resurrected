// ABuildingParticlesNode (SimJP.exe): one of the particle effects of a building. The name is in the decorated name of
// AUnitBuilding::GetBuildingParticles; the class of its contents is not named anywhere: name guess.
#ifndef ABUILDINGPARTICLES_H
#define ABUILDINGPARTICLES_H
#include "TCString.h"
#include "TNodeList.h"

class AAvoidanceBeconParticles;

class ABuildingParticles
{
public:
    void f4e3090(float deltaTime);
    void f4e3380(bool active);
    int f4e5150();                               // the type of the particles
    AAvoidanceBeconParticles* f4e5170();
    const Toshi::TCString* f4e5180();            // the name
};

class ABuildingParticlesNode : public Toshi::TNodeList<ABuildingParticlesNode>::TNode
{
public:
    /* 0x0C */ ABuildingParticles m_oParticles;
};

#endif
