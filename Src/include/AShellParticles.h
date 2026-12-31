// AShellParticles (SimJP.exe): the shell casings thrown out by a gun.
#ifndef ASHELLPARTICLES_H
#define ASHELLPARTICLES_H
#include "TMath.h"
#include "AParticles.h"

class AShellParticles : public AParticles
{
public:
    virtual ~AShellParticles();
    virtual AParticleSystem::MESH GetMeshType();
    void SetEjectionForce(const float& force);
    void SetModel(AParticleSystem::MESH mesh);

private:
    /* 0x1C */ Toshi::TVector3 m_vecForceDir;
    /* 0x28 */ unsigned char m_unk28[0xC];
    /* 0x34 */ Toshi::TVector3 m_oMeshPosition;       // names: caller (Render places and turns the mesh with them)
    /* 0x40 */ Toshi::TVector3 m_oRotationAxis;
    /* 0x4C */ AParticleSystem::MESH m_eMesh;
    /* 0x50 */ float m_fRotationAngle;
    /* 0x54 */ float m_fEjectionForce;
    static float m_fWeight;
public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetForceDir(const Toshi::TVector3& direction)
    {
        m_vecForceDir = direction;
    }

protected:
    virtual void Render();

public:
    AShellParticles();
};

#endif
