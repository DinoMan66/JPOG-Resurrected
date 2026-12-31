// Toshi::TTerrainShader: the platform independent terrain shader that TTerrainInterface talks to.
// Its Direct3D version is TTerrainShaderHAL (TTerrainShaderD3D.dll); the slots below follow that
// DLL's vtable. Only the slots TTerrainInterface calls so far are named.
#ifndef TTERRAINSHADER_H
#define TTERRAINSHADER_H
#include "TShader.h"
#include "TVector.h"

struct IDirect3DTexture8;

namespace Toshi {

class TSun;
class TAtmosphere;
class TTerrainMesh;
class TOrderTable;
class TRenderInterface;
class TTerrainInterface;
class TTerrainShaderHAL;

class TTerrainMaterial : public TMaterial
{
    TOSHI_DECLARE_CLASS(TTerrainMaterial)
public:
    TTerrainMaterial();
    virtual ~TTerrainMaterial();
    friend class TTerrainShaderHAL;     // CreateMaterial sets the shader
    virtual void SetUVMatrix(TMatrix44* matrix, int stage) = 0;         // slot 12 (pure in 0x1014e200)

protected:
    /* 0x40 */ unsigned int m_auiUnk40[3];      // copied as one block by TTerrainMaterialHAL's copy constructor
};

class TTerrainShader : public TShader
{
public:
    TTerrainShader();                                                   // out of line (0x1250), not exported
    virtual void vf12();                                                // slot 12
    virtual void vf13();                                                // slot 13
    virtual void vf14();                                                // slot 14
    virtual void SetLightColours(TVector3& first, TVector3& second);    // slot 15
    virtual void SetGrassModulateScale(float scale);                    // slot 16
    virtual void SetWaterHeight(float height);                          // slot 17
    // Gives a mesh the section's grass mask, strata and two kinds of shadow (ASimJPTerrain::Precache).
    virtual void RenderToTexture(TTerrainMesh* mesh, unsigned int grassMask, unsigned char* strata, unsigned char* shadow2, unsigned char* shadow);   // slot 18
    virtual void vf19(float value);                                     // slot 19
    virtual void vf20();                                                // slot 20
    virtual void vf21();                                                // slot 21
    virtual void vf22();                                                // slot 22
    virtual void vf23(float first, float second);                       // slot 23
    virtual void SetSunTheta(float);                                    // slot 24
    virtual void SetSunIntensity(float);                                // slot 25
    virtual void SetBetaRayMult(float);                                 // slot 26
    virtual void SetBetaMieMult(float);                                 // slot 27
    virtual void SetInscatteringMult(float);                            // slot 28
    virtual void SetHG(float);                                          // slot 29
    virtual void SetReflectance(float);                                 // slot 30
    virtual void SetScatteringNear(float);                              // slot 31
    virtual void SetScatteringFar(float);                               // slot 32
    virtual float GetDropletFreq();                                     // slot 33
    virtual void vf34();                                                // slot 34
    virtual float GetWindX();                                           // slot 35
    virtual float GetWindY();                                           // slot 36
    virtual float GetDropletMinSize();                                  // slot 37
    virtual float GetDropletMaxSize();                                  // slot 38
    virtual float GetSunTheta();                                        // slot 39
    virtual float GetSunIntensity();                                    // slot 40
    virtual float GetBetaRayMult();                                     // slot 41
    virtual float GetBetaMieMult();                                     // slot 42
    virtual float GetInscatteringMult();                                // slot 43
    virtual float GetHG();                                              // slot 44
    virtual float GetReflectance();                                     // slot 45
    virtual float GetScatteringNear();                                  // slot 46
    virtual float GetScatteringFar();                                   // slot 47
    virtual TSun* GetSun();                                             // slot 48
    virtual TAtmosphere* GetAtmosphere();                               // slot 49
    virtual void vf50(bool paused);                                     // slot 50 name: guess for the parameter (AStartMenuState::OnInsertion)
    virtual bool IsHighEndTerrain();                                    // slot 51
    virtual bool IsTerrainDetailPass();                                 // slot 52
    virtual bool IsHighEndWater();                                      // slot 53
    virtual void EnableHighEndTerrain(bool enable);                     // slot 54
    virtual void EnableTerrainDetailPass(bool enable);                  // slot 55
    virtual void EnableHighEndWater(bool enable);                       // slot 56
    virtual bool IsCapableHighEndTerrain();                             // slot 57
    virtual bool IsCapableTerrainDetailPass();                          // slot 58
    virtual bool IsCapableHighEndWater();                               // slot 59
    virtual bool IsCapableGrass();                                      // slot 60
    virtual void ClearEnvMap(unsigned int colour);                      // slot 61
    virtual void SetSkySize(unsigned int sizeX, unsigned int sizeZ, float scaleX, float scaleZ);    // slot 62
    virtual void SetWaterSize(unsigned int sizeX, unsigned int sizeZ, float scaleX, float scaleZ);  // slot 63
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69(int unk, float waterDepth);                       // slot 69 (UpdateWaterDepth)
    virtual void vf70();
    virtual void vf71();
    virtual TTerrainMaterial* CreateMaterial(const char* name) = 0;     // slot 72
    virtual TTerrainMaterial* CreateDecalMaterial(const char* name) = 0; // slot 73
    virtual TTerrainMesh* CreateMesh(const char* name) = 0;             // slot 74
    virtual unsigned int GetNumRendPackets();                           // slot 75
    virtual void EnableRenderEnvMap(bool enable);                       // slot 76
    virtual TRenderInterface* GetRenderer() const;                      // slot 77 names 77-79: the Direct3D version's overrides
    virtual TOrderTable* GetOrderTable();                               // slot 78
    virtual void SetSkyTex(int index, IDirect3DTexture8* texture);      // slot 79
    virtual void SetSkyBlend(int from, int to, float blend);            // slot 80
    virtual void SetLowEndSkyCols(const TVector3& first, const TVector3& second, const TVector3& third, const TVector3& fourth);  // slot 81

protected:
    friend class TTerrainInterface;                                     // sets and clears m_pTerrain

    /* 0x30 */ unsigned char m_unk30[0x30];
    /* 0x60 */ TTerrainInterface* m_pTerrain;
};

// Toshi::TGrassShader: the platform independent grass shader (TTerrainInterface::m_pGrassShader).
// Its Direct3D version is TGrassShaderHAL; slot order from that DLL's base vtable
// (Notes/classes.csv), names and types from TGrassShaderHAL's exported overrides.
class TTerrainInterface;
class TTextureResource;
class TVertexFactoryResourceInterface;

class TGrassMaterial : public TMaterial
{
    TOSHI_DECLARE_CLASS(TGrassMaterial)
public:
    TGrassMaterial();
    // the HAL shader sets the shader through the protected base setter
    friend class TGrassShaderHAL;

    void SetTexture(int stage, TTextureResource* texture) { m_apTextures[stage] = texture; }

protected:
    /* 0x40 */ TTextureResource* m_apTextures[1];
};


class TGrassMesh : public TMesh
{
    TOSHI_DECLARE_CLASS(TGrassMesh)
public:
    TGrassMesh();
    virtual ~TGrassMesh();
    // the HAL shader sets the shader and material through the protected base setters
    friend class TGrassShaderHAL;

    virtual bool Create(unsigned int type, const TVector3& position);   // slot 11
    virtual bool ComputeHeightStream() = 0;                             // slot 12

    void SetPosition(const TVector3& position) { m_oUnk40 = position; }     // names of the two: guess (ActivateTerrainSection)
    void SetSectionFlags(unsigned int flags) { m_unk38 = flags; }

protected:
    virtual bool Allocate() = 0;                                        // slot 13
    virtual void Deallocate() = 0;                                      // slot 14

    /* 0x38 */ unsigned int m_unk38;
    /* 0x3C */ unsigned int m_unk3C;
    /* 0x40 */ TVector3 m_oUnk40;
};



class TGrassShader : public TShader
{
public:
    TGrassShader();
    bool f100119b0(TTerrainInterface* terrain);                         // creates the resource
    TTerrainInterface* f100119a0();                                     // the terrain
    /* 0x30 */ TVertexFactoryResourceInterface* m_pVertexFactory;       // destroyed with the shader (TGrassShaderHAL::OnDestroy)
    /* 0x34 */ unsigned char m_unk34[0x8];
    /* 0x3C */ TResource* m_pIndexFactory;                              // name: caller (TGrassShaderHAL::Create)
    /* 0x40 */ TTerrainInterface* m_pTerrain;                           // name: caller (TGrassShaderHAL::IsCapableGrass)
    /* 0x44 */ TVector3 m_unk44;                                       // how far the wind moves the grass in x and z
    /* 0x50 */ unsigned char m_unk50[4];
    /* 0x54 */ int m_unk54;                                             // cleared when the weather ends (AWeatherManager::OnDestroy)

public:
    virtual bool IsLightScattering() = 0;                               // slot 12
    virtual void SetLightScattering(bool lightScattering) = 0;          // slot 13
    virtual bool Create(TTerrainInterface* pTerrain) = 0;               // slot 14
    virtual void ResetGrass(TTerrainInterface* pTerrain) = 0;           // slot 15
    virtual TGrassMaterial* CreateMaterial(const char* name) = 0;       // slot 16
    virtual TGrassMesh* CreateMesh(const char* name) = 0;               // slot 17
    virtual void SetSunTheta(float theta) = 0;                          // slot 18
    virtual void SetSunIntensity(float intensity) = 0;                  // slot 19
    virtual void SetBetaRayMult(float multiplier) = 0;                  // slot 20
    virtual void SetBetaMieMult(float multiplier) = 0;                  // slot 21
    virtual void SetInscatteringMult(float multiplier) = 0;             // slot 22
    virtual void SetHG(float g) = 0;                                    // slot 23
    virtual void SetReflectance(float reflectance) = 0;                 // slot 24
    virtual float GetSunTheta() = 0;                                    // slot 25
    virtual float GetSunIntensity() = 0;                                // slot 26
    virtual float GetBetaRayMult() = 0;                                 // slot 27
    virtual float GetBetaMieMult() = 0;                                 // slot 28
    virtual float GetInscatteringMult() = 0;                            // slot 29
    virtual float GetHG() = 0;                                          // slot 30
    virtual float GetReflectance() = 0;                                 // slot 31
    virtual void SetAmbient(TVector3& colour) = 0;                      // slot 32
    virtual void SetSun(TVector3& colour) = 0;                          // slot 33
    virtual void SetAlphaNear(float alpha) = 0;                         // slot 34
    virtual void SetAlphaFar(float alpha) = 0;                          // slot 35
    virtual float GetAlphaNear() = 0;                                   // slot 36
    virtual float GetAlphaFar() = 0;                                    // slot 37
    virtual bool IsCapableGrass(TTerrainShader* pTerrainShader) = 0;    // slot 38
    virtual bool IsGrass() = 0;                                         // slot 39
    virtual void EnableGrass(bool enable) = 0;                          // slot 40
};

class TWaterMaterial;
class TWaterMesh;

// Toshi::TWaterShader: the platform independent water shader (TTerrainInterface::m_pWaterShader).
// Its Direct3D version is TWaterShaderHAL; slot order from that DLL's vtables (Notes/classes.csv), names
// and types from TWaterShaderHAL's exported overrides.
class TWaterShader : public TShader
{
    TOSHI_DECLARE_CLASS(TWaterShader)
public:
    TWaterShader();
    virtual void vf12();                                                // slot 12
    virtual void vf13();                                                // slot 13
    virtual bool Create(TTerrainInterface* terrain);                    // slot 14
    virtual void vf15(TTerrainInterface* terrain);                      // slot 15, called after Create and when the terrain goes away
    virtual TWaterMaterial* CreateMaterial(const char* name) = 0;       // slot 16
    virtual TWaterMesh* CreateMesh(const char* name) = 0;               // slot 17
    virtual bool Render() = 0;                                          // slot 18
    virtual void SetSunTheta(float theta);                              // slot 19
    virtual void SetSunIntensity(float intensity);                      // slot 20
    virtual void SetBetaRayMult(float multiplier);                      // slot 21
    virtual void SetBetaMieMult(float multiplier);                      // slot 22
    virtual void SetInscatteringMult(float multiplier);                 // slot 23
    virtual void SetHG(float g);                                        // slot 24
    virtual void SetReflectance(float reflectance);                     // slot 25
    virtual float GetSunTheta();                                        // slot 26
    virtual float GetSunIntensity();                                    // slot 27
    virtual float GetBetaRayMult();                                     // slot 28
    virtual float GetBetaMieMult();                                     // slot 29
    virtual float GetInscatteringMult();                                // slot 30
    virtual float GetHG();                                              // slot 31
    virtual float GetReflectance();                                     // slot 32
    virtual void SetAmbient(TVector3& colour);                          // slot 33
    virtual void SetSun(TVector3& direction);                           // slot 34
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();

protected:
    /* 0x30 */ unsigned int m_unk30;
    /* 0x34 */ TResource* m_unk34;
    /* 0x38 */ unsigned int m_unk38;
    /* 0x3C */ unsigned int m_unk3C;
    /* 0x40 */ TTerrainInterface* m_pTerrain;     // name: caller (TWaterShaderHAL::Create)
    /* 0x44 */ TVector3 m_oUnk44;
    /* 0x50 */ float m_fUnk50;
    /* 0x54 */ unsigned int m_unk54;
};

} // namespace Toshi
#endif
