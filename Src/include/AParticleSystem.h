// AParticleSystem (SimJP.exe): owns the particle effects and their meshes.
#ifndef APARTICLESYSTEM_H
#define APARTICLESYSTEM_H
#include "TCString.h"
#include "TObject.h"
#include "TTask.h"
#include "TNodeList.h"
#include "TVector.h"
class AFlyingModelParticles;
class ASparkParticles;

namespace Toshi
{
class TCString;
class TPlane;
}
#include "TTextureResource.h"

class AAnimParticleLibrary;
class ASplashParticles;
class ARainParticles;

extern Toshi::TCString g_8ae080[];
extern class AParticleSystem* g_853840;       // a second pointer to the system; the particle classes use it

using Toshi::TClass;
using Toshi::TObject;

class AAnimatableObject;
class AParticles;
class AAvoidanceBeconParticles;
class AButterflyParticles;
class ACloudParticles;
class ADebrisParticles;
class AElectricFenceParticles;
class AFireDisasterParticles;
class AFireParticles;
class ALandModelParticles;
class ALensFlareGroupParticles;
class ALensFlareLocatorParticles;
class ALensFlareParticles;
class AMistParticles;
class AMusterPulseParticles;
class APuffCloudParticles;
class ARoadPoint;
class ARopeParticles;
class AShellParticles;
class ASmokeParticles;
class ATornadoParticles;
class AUnit;
class AParticleSystem : public Toshi::TTask
{
    friend class AShellParticles;
    TOSHI_DECLARE_CLASS(AParticleSystem)

public:
    void StopParticles(AParticles* particles);
    AParticleSystem();

public:
    enum MESH { };
    enum DEBRIS { };
    enum MATERIAL                       // the names come from the texture files in sm_aszTexName
    {
        MATERIAL_SMOKE2,
        MATERIAL_FIRE,
        MATERIAL_BLOODPAR,
        MATERIAL_TORN128,
        MATERIAL_TORNADD,
        MATERIAL_FWAVE128,
        MATERIAL_LFLARE2,
        MATERIAL_SPLASH,
        MATERIAL_ROPE,
        MATERIAL_BFLY01,
        MATERIAL_PUFCLD,
        NUM_MATERIAL_TEXTURES,
        MATERIAL_NONE = 13              // name: caller (FindMaterial returns it for an unknown name)
    };
    enum ELECTRICFENCE { };

    // The kinds of effects the system keeps ready, named after the functions that hand them out.
    enum PARTICLES
    {
        PARTICLES_GENERIC = 0,
        PARTICLES_FIREDISASTER = 3,
        PARTICLES_TORNADO = 5,
        PARTICLES_DEBRIS = 7,
        PARTICLES_SHELL = 10,
        PARTICLES_MIST = 11,
        PARTICLES_CLOUDS = 12,
        PARTICLES_AVOIDANCEBECON = 13,
        PARTICLES_MUSTERPULSE = 14,
        PARTICLES_ROPE = 15,
        PARTICLES_ELECTRICFENCE = 16,
        PARTICLES_LENSFLARE = 17,
        PARTICLES_LENSFLAREGROUP = 18,
        PARTICLES_LENSFLARELOCATOR = 19,
        PARTICLES_RAT = 21,
        PARTICLES_BUTTERFLY = 22,
        PARTICLES_PUFFCLOUD = 23,
        NUM_PARTICLES = 24
    };

    // An animated model that particles are drawn with, and the kind of model it is.
    class AAnimatableObjectNode : public Toshi::TNodeList<AAnimatableObjectNode>::TNode
    {
    public:
        ~AAnimatableObjectNode();

        /* 0x0C */ AAnimatableObject* m_pObject;
        /* 0x10 */ int m_eMesh;
    };

    // One effect, in the list of the free ones of its kind or in a list of the active ones.
    // name: guess (like AAnimatableObjectNode; the original's own name is not exported)
    struct AParticlesNode : public Toshi::TNodeList<AParticlesNode>::TNode
    {
        /* 0x0C */ AParticles* m_pParticles;
        /* 0x10 */ int m_eType;
    };

    // The particles of one material that wait to be drawn together. name: guess (PreSceneRender empties one per material)
    struct ParticleBatch
    {
        ParticleBatch()
        {
            for (int i = 0; i < 13; i++)
            {
                m_aiUnk00[i] = 0;
            }
            m_unk38 = 0;
            m_unk34 = 0;
            m_unk3C = 0;
            m_unk40 = 0;
        }
        bool IsUsed()
        {
            return m_aiUnk00[0] != 0;
        }
        void f6d47d0();

        /* 0x00 */ int m_aiUnk00[13];
        /* 0x34 */ int m_unk34;
        /* 0x38 */ int m_unk38;
        /* 0x3C */ int m_unk3C;
        /* 0x40 */ int m_unk40;
    };

    __declspec(dllexport) const Toshi::TCString& GetMeshName(MESH mesh)
    {
        return g_8ae080[mesh];
    }
    __declspec(dllexport) unsigned int GetNumClipPlanes()
    {
        return m_uiNumClipPlanes;
    }
    __declspec(dllexport) Toshi::TPlane* GetCurClipPlanes()
    {
        return m_aoClipPlanes;
    }
    __declspec(dllexport) const Toshi::TVector3& GetUpVertOffset()
    {
        return m_oUpVertOffset;
    }
    __declspec(dllexport) const Toshi::TVector3& GetRightVertOffset()
    {
        return m_oRightVertOffset;
    }
    __declspec(dllexport) const Toshi::TVector3& GetBRVertOffset()
    {
        return m_oBRVertOffset;
    }
    __declspec(dllexport) const Toshi::TVector3& GetBLVertOffset()
    {
        return m_oBLVertOffset;
    }
    __declspec(dllexport) const Toshi::TVector3& GetTRVertOffset()
    {
        return m_oTRVertOffset;
    }
    __declspec(dllexport) const Toshi::TVector3& GetTLVertOffset()
    {
        return m_oTLVertOffset;
    }
    __declspec(dllexport) AAnimParticleLibrary* GetAnimParticleLibrary()
    {
        return m_pAnimParticleLibrary;
    }
    ARainParticles* CreateRainParticles();
    virtual bool OnLostDevice();
    virtual bool OnResetDevice();

private:
    static int m_aiNumSystems[];
    static const char* sm_aszTexName[];
    static AParticleSystem* sm_pParticleSystem;

    void InitParticleTweak();
    void CreateMeshes();
    void DestroyMeshes();

private:
    /* 0x024 */ Toshi::TTextureResource* m_apMaterials[13];
    /* 0x058 */ int m_aiUnk58[13];
    /* 0x08C */ Toshi::TNodeList<AAnimatableObjectNode> m_oUnk8C;
    /* 0x09C */ Toshi::TNodeList<AAnimatableObjectNode> m_oUnk9C;
    /* 0x0AC */ Toshi::TNodeList<AAnimatableObjectNode> m_aoFreeMeshes[17];     // one list for each MESH
    /* 0x1BC */ Toshi::TNodeList<AAnimatableObjectNode> m_oUsedMeshes;
    /* 0x1CC */ Toshi::TNodeList<AParticlesNode> m_aoFreeParticles[NUM_PARTICLES];
    /* 0x34C */ Toshi::TNodeList<AParticlesNode> m_oActiveParticles;
    /* 0x35C */ Toshi::TNodeList<AParticlesNode> m_oPreSceneParticles;          // name: caller (PreSceneRender draws them)
    /* 0x36C */ int m_aiUnk36C[NUM_PARTICLES];
    /* 0x3CC */ int m_unk3CC;
    /* 0x3D0 */ Toshi::TPlane m_aoClipPlanes[6];
    /* 0x430 */ unsigned int m_uiNumClipPlanes;
    /* 0x434 */ Toshi::TVector3 m_oBLVertOffset;
    /* 0x440 */ Toshi::TVector3 m_oBRVertOffset;
    /* 0x44C */ Toshi::TVector3 m_oTLVertOffset;
    /* 0x458 */ Toshi::TVector3 m_oTRVertOffset;
    /* 0x464 */ Toshi::TVector3 m_oRightVertOffset;
    /* 0x470 */ Toshi::TVector3 m_oUpVertOffset;
    /* 0x47C */ ParticleBatch m_aoBatches[13];                                  // one for each MATERIAL
    /* 0x7F0 */ AAnimParticleLibrary* m_pAnimParticleLibrary;

public:
    ASparkParticles* CreateConstantSparkParticles(const Toshi::TVector3& position, const Toshi::TVector3& direction, float a, float b, float c, float d, float e, float f);

public:
    int GetMaterialWidth(MATERIAL material);
    int GetMaterialHeight(MATERIAL material);
public:
    virtual bool Create();

protected:
    virtual bool OnUpdate(float);

private:
    virtual void OnDestroy();

public:
    static MATERIAL __stdcall FindMaterial(Toshi::TCString const &);
    AAvoidanceBeconParticles * CreateWaterSplashParticles(Toshi::TVector3 const &);
    AShellParticles * CreateShell(Toshi::TVector3 const &, Toshi::TVector3 const &, MESH);
    AAvoidanceBeconParticles * CreateAvoidanceBeconParticles(Toshi::TVector3 const &);
    AMusterPulseParticles * CreateMusterPulseParticles();
    ARopeParticles * CreateRopeParticles();
    ACloudParticles * CreateClouds(Toshi::TVector3 const &, float, float);
    ALensFlareParticles * CreateLensFlareParticles();
    ALensFlareGroupParticles * CreateLensFlareGroupParticles();
    ALensFlareLocatorParticles * CreateLensFlareLocatorParticles();
    ALandModelParticles * CreateRatParticles(ARoadPoint *, unsigned int);
    AButterflyParticles * CreateButterflyParticles(Toshi::TVector3 const &);
    AFireDisasterParticles * CreateFireDisaster(Toshi::TVector3 const &);
    AParticles * CreateParticles(Toshi::TVector3 const &);
    ATornadoParticles * CreateTornadoParticles(AUnit *);
    AElectricFenceParticles * CreateElectricFenceParticles(Toshi::TVector3 const &, ELECTRICFENCE, bool);

protected:
    AAnimatableObject * GetAnimatableMesh(MESH);
    AAnimatableObjectNode * GetExclusiveAnimatableMesh(MESH);
    void FreeExclusiveAnimatableMesh(AAnimatableObjectNode *);
    void FreeExclusiveAnimatableMeshList(Toshi::TNodeList<AAnimatableObjectNode> &);

public:
    void StopOwnedParticles(AUnit *);

public:
    void StopAllParticles();

public:
    void PreSceneRender(Toshi::TPlane *, unsigned int);
    void LoadParticleSettingsLibrary();

public:
    AMistParticles * CreateMistParticles(Toshi::TVector3 const &, float, float, float);
    ADebrisParticles * CreateDebris(Toshi::TVector3 const &, Toshi::TVector3 const &, Toshi::TVector3 const &, DEBRIS, Toshi::TVector3 const &, float);
    APuffCloudParticles * CreatePuffCloudParticles(Toshi::TVector3 const &, float, bool);

public:
    ASmokeParticles * CreateSmokeParticles(Toshi::TVector3 const &);
    AFireParticles * CreateFireParticles(Toshi::TVector3 const &);
    ASplashParticles* CreateSplashParticles(const Toshi::TVector3&, const Toshi::TVector3&, float, float, float, float, float, float);

public:
    bool CreateModels();
    bool DestroyModels();

public:
    AFlyingModelParticles* CreateBirds(const Toshi::TVector3& position, const Toshi::TVector3& direction, float speed, MESH mesh, bool loop);
};

#endif
