// AShellParticles (SimJP.exe): the shell casings thrown out by a gun.
#ifndef ASHELLPARTICLES_H
#define ASHELLPARTICLES_H
#include "TMath.h"
#include "AParticleSystem.h"

class AShellParticles
{
public:
    virtual AParticleSystem::MESH GetMeshType();
    void SetEjectionForce(const float& force);
    void SetModel(AParticleSystem::MESH mesh);

private:
    /* 0x04 */ unsigned char m_unk04[0x18];
    /* 0x1C */ Toshi::TVector3 m_vecForceDir;
    /* 0x28 */ unsigned char m_unk28[0x24];
    /* 0x4C */ AParticleSystem::MESH m_eMesh;
    /* 0x50 */ unsigned char m_unk50[4];
    /* 0x54 */ float m_fEjectionForce;
public:
    void SetForceDir(const Toshi::TVector3& direction);
};

#endif
