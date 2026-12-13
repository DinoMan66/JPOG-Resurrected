// AParticleSystem (SimJP.exe): owns the particle effects and their meshes.
#ifndef APARTICLESYSTEM_H
#define APARTICLESYSTEM_H
#include "TObject.h"
#include "TVector.h"
class ASparkParticles;

namespace Toshi
{
class TCString;
class TPlane;
}
#include "TTextureResource.h"

class AAnimParticleLibrary;
class ARainParticles;

extern Toshi::TCString g_8ae080[];

using Toshi::TClass;
using Toshi::TObject;

class AParticleSystem : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParticleSystem)

public:
    enum MESH { };

    const Toshi::TCString& GetMeshName(MESH mesh);
    unsigned int GetNumClipPlanes();
    Toshi::TPlane* GetCurClipPlanes();
    const Toshi::TVector3& GetUpVertOffset();
    const Toshi::TVector3& GetRightVertOffset();
    const Toshi::TVector3& GetBRVertOffset();
    const Toshi::TVector3& GetBLVertOffset();
    const Toshi::TVector3& GetTRVertOffset();
    const Toshi::TVector3& GetTLVertOffset();
    AAnimParticleLibrary* GetAnimParticleLibrary();
    ARainParticles* CreateRainParticles();
    virtual bool OnResetDevice();
    virtual bool OnLostDevice();

private:
    void InitParticleTweak();
    void CreateMeshes();
    void DestroyMeshes();

private:
    /* 0x004 */ unsigned char m_unk004[0x20];
    /* 0x024 */ Toshi::TTextureResource* m_apMaterials[8];
    /* 0x044 */ unsigned char m_unk044[0x38C];
    /* 0x3D0 */ unsigned char m_aClipPlaneData[0x60];
    /* 0x430 */ unsigned int m_uiNumClipPlanes;
    /* 0x434 */ Toshi::TVector3 m_oBLVertOffset;
    /* 0x440 */ Toshi::TVector3 m_oBRVertOffset;
    /* 0x44C */ Toshi::TVector3 m_oTLVertOffset;
    /* 0x458 */ Toshi::TVector3 m_oTRVertOffset;
    /* 0x464 */ Toshi::TVector3 m_oRightVertOffset;
    /* 0x470 */ Toshi::TVector3 m_oUpVertOffset;
    /* 0x47C */ unsigned char m_unk47C[0x374];
    /* 0x7F0 */ AAnimParticleLibrary* m_pAnimParticleLibrary;

public:
    ASparkParticles* CreateConstantSparkParticles(const Toshi::TVector3& position, const Toshi::TVector3& direction, float a, float b, float c, float d, float e, float f);

public:
    enum MATERIAL { };
    int GetMaterialWidth(MATERIAL material);
    int GetMaterialHeight(MATERIAL material);
};

#endif
