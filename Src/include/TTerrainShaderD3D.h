// The terrain, grass and water shaders of TTerrainShaderD3D.dll (accessors and empty overrides).
// Member names follow the exported accessor that reads or writes them.
#ifndef TTERRAINSHADERD3D_H
#define TTERRAINSHADERD3D_H
#include "TShader.h"
#include "TRenderD3DInterface.h"
#include "TTerrainShader.h"
#include "TVector.h"
#include "TOrderTable.h"
#include "TAtmosphere.h"

// The HAL classes are exported whole (their implicit copy constructors are in the export table).
#ifdef TTERRAINSHADERD3D_EXPORTS
#define TTERRAINSHADERD3D_API __declspec(dllexport)
#else
#define TTERRAINSHADERD3D_API
#endif

struct IDirect3DVertexBuffer8;
struct IDirect3DTexture8;
struct IDirect3DSurface8;

namespace Toshi {

class TRenderD3DInterface;
class TTerrainDecal;
class TTerrainInterface;
class TAtmosphere;
class TSun;
class TGrassShaderHAL;
class TTerrainShaderHAL;
class TWaterShaderHAL;

// The platform independent materials, meshes and shaders that the HAL classes below derive from.
// They are not exported, but each has its own TClass (the class name strings "TTerrainMaterial",
// "TTerrainMesh", "TGrassMesh", "TWaterShader", "TWaterMaterial", "TWaterMesh" in the DLL) and the HAL
// constructors and destructors call their out-of-line constructors and destructors (0x17e0, 0x15a0,
// 0x11760, 0x15ab0, 0x15d60, 0x15bb0; 0x1800, 0x1780, 0x118b0, 0x15d00). TWaterShader and
// TWaterMaterial declare no destructor: ~TWaterShaderHAL and ~TWaterMaterialHAL call ~TShader and
// ~TMaterial directly. Only the members their constructors set are named by offset; their own
// virtual functions are not declared yet.
class TTerrainMaterial : public TMaterial
{
    TOSHI_DECLARE_CLASS(TTerrainMaterial)
public:
    TTerrainMaterial();
    virtual ~TTerrainMaterial();
    friend class TTerrainShaderHAL;     // CreateMaterial sets the shader
    virtual void SetUVMatrix(TMatrix44* matrix, int stage) = 0;         // slot 12 (pure in 0x1014e200)
};

class TTerrainMesh : public TMesh
{
    TOSHI_DECLARE_CLASS(TTerrainMesh)
public:
    TTerrainMesh();
    virtual ~TTerrainMesh();
    friend class TTerrainShaderHAL;     // CreateMesh sets the shader

protected:
    /* 0x38 */ unsigned char m_unk38[0xC];
    /* 0x44 */ unsigned int m_unk44;
    /* 0x48 */ unsigned short m_unk48;
    /* 0x4C */ unsigned int m_unk4C;
    /* 0x50 */ unsigned short m_unk50;
    /* 0x54 */ unsigned char m_unk54[4];
    /* 0x58 */ TResource* m_unk58;                 // two parts of the vertex and index pools
    /* 0x5C */ TResource* m_unk5C;
};

class TGrassMesh : public TMesh
{
    TOSHI_DECLARE_CLASS(TGrassMesh)
public:
    TGrassMesh();
    virtual ~TGrassMesh();
    // the HAL shader sets the shader and material through the protected base setters
    friend class TGrassShaderHAL;

private:
    /* 0x38 */ unsigned int m_unk38;
    /* 0x3C */ unsigned int m_unk3C;
    /* 0x40 */ TVector3 m_oUnk40;
};

class TWaterMaterial : public TMaterial
{
    TOSHI_DECLARE_CLASS(TWaterMaterial)
public:
    TWaterMaterial();
};

class TWaterMesh : public TMesh
{
    TOSHI_DECLARE_CLASS(TWaterMesh)
public:
    TWaterMesh();
    virtual ~TWaterMesh();
    // the HAL shader sets the shader through the protected base setter
    friend class TWaterShaderHAL;

private:
    /* 0x38 */ unsigned int m_unk38;
    /* 0x3C */ unsigned int m_unk3C;
    /* 0x40 */ TVector3 m_oUnk40;
};

class TWaterShader : public TShader
{
    TOSHI_DECLARE_CLASS(TWaterShader)
public:
    TWaterShader();
    virtual bool Create(TTerrainInterface* terrain);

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

// the grass material (0x11910, "TGrassMaterial"): no destructor of its own, ~TGrassMaterialHAL
// calls ~TMaterial directly
class TGrassMaterial : public TMaterial
{
    TOSHI_DECLARE_CLASS(TGrassMaterial)
public:
    TGrassMaterial();
    // the HAL shader sets the shader through the protected base setter
    friend class TGrassShaderHAL;
};

class TTERRAINSHADERD3D_API TGrassMaterialHAL : public TGrassMaterial
{
    TOSHI_DECLARE_CLASS(TGrassMaterialHAL)
public:
    TGrassMaterialHAL();
    virtual ~TGrassMaterialHAL();
    TGrassShaderHAL* GetShader();
    TRenderD3DInterface* GetRenderer() const;

private:
    /* 0x40 */ unsigned int m_unk40;
    /* 0x44 */ unsigned int m_unk44;
    /* 0x48 */ unsigned int m_unk48;
};

class TTERRAINSHADERD3D_API TGrassMeshHAL : public TGrassMesh
{
    TOSHI_DECLARE_CLASS(TGrassMeshHAL)
public:
    TGrassMeshHAL();
    virtual ~TGrassMeshHAL();
    virtual bool Render();
    IDirect3DVertexBuffer8* GetDynamicVertexBuffer();
    TVector3& GetAverageWorldspaceCentre();
    TGrassMaterialHAL* GetMaterial();
    TGrassShaderHAL* GetShader();

private:
    /* 0x4C */ TVector3 m_oAverageWorldspaceCentre;
    /* 0x58 */ IDirect3DVertexBuffer8* m_pDynamicVertexBuffer;
};

class TGrassShaderHAL : public TGrassShader
{
    TOSHI_DECLARE_CLASS(TGrassShaderHAL)
public:
    TGrassShaderHAL();
    virtual ~TGrassShaderHAL();
protected:
    void ValidateMeshType1();
    void InvalidateMeshType1();
    void DestroyMeshType1();
public:
    virtual bool OnResetDevice();
    virtual bool OnLostDevice();
    unsigned long GetVertexShaderHandle();
    virtual bool IsGrass();
    virtual float GetAlphaFar();
    virtual float GetAlphaNear();
    virtual void SetAlphaFar(float alphaFar);
    virtual void SetAlphaNear(float alphaNear);
    virtual float GetReflectance();
    virtual float GetHG();
    virtual float GetInscatteringMult();
    virtual float GetBetaMieMult();
    virtual float GetBetaRayMult();
    virtual float GetSunIntensity();
    virtual float GetSunTheta();
    virtual void SetReflectance(float reflectance);
    TVector2* GetType1CentreArray();
    unsigned long GetPixelShaderHandle();
    bool HighEndGrassStatus();
    virtual bool IsLightScattering();
    TOrderTable* GetOrderTable();
    virtual void SetHG(float g);
    virtual void SetInscatteringMult(float multiplier);
    virtual void SetBetaMieMult(float multiplier);
    virtual void SetBetaRayMult(float multiplier);
    virtual void SetSunIntensity(float intensity);
    virtual void SetSunTheta(float theta);
    virtual void SetSun(TVector3& direction);
    virtual void SetAmbient(TVector3& colour);
    virtual void SetLightScattering(bool lightScattering);
    virtual TGrassMaterial* CreateMaterial(const char* name);
    virtual TGrassMesh* CreateMesh(const char* name);
    virtual void Invalidate();
    virtual bool Create(TTerrainInterface* terrain);
    virtual void ResetGrass(TTerrainInterface* terrain);
    virtual void OnDestroy();
    virtual bool IsCapableGrass(TTerrainShader* terrainShader);
    virtual void EnableGrass(bool enable);
    virtual bool Validate();
    virtual void Flush();
    virtual void Render(TRenderPacket* packet);
    bool HighEndGrassCapable();

protected:
    float QuickExp(float x);

private:
    /* 0x58 */ unsigned char m_unk58[0xC];
    /* 0x64 */ unsigned long m_dwVertexShader;
    /* 0x68 */ unsigned long m_dwPixelShader;
    /* 0x6C */ TOrderTable m_oOrderTable;
    /* 0xAC */ TMaterial* m_unkAC;                         // the material every new grass mesh gets
    /* 0xB0 */ TResource* m_unkB0;
    /* 0xB4 */ TVector3 m_oAmbient;
    /* 0xC0 */ TVector3 m_oSunDirection;
    /* 0xCC */ float m_fAlphaNear;
    /* 0xD0 */ float m_fAlphaFar;
    /* 0xD4 */ float m_unkD4;
    /* 0xD8 */ float m_unkD8;
    /* 0xDC */ float m_unkDC;
    /* 0xE0 */ bool m_bGrass;
    /* 0xE1 */ bool m_bHighEndGrass;
    /* 0xE2 */ bool m_bLightScattering;
    /* 0xE4 */ TResource* m_unkE4;
    /* 0xE8 */ TResource* m_unkE8;
    /* 0xEC */ TVector2* m_pType1Centres;

    static float ms_fReflectance;
    static float ms_fHG;
    static float ms_fInscatteringMult;
    static float ms_fBetaMieMult;
    static float ms_fBetaRayMult;
    static float ms_fSunIntensity;
    static float ms_fSunTheta;
    // the grass shader's own sky model (not exported; named after the terrain shader's)
    static TAtmosphere ms_oAtmosphere;
    static TSun ms_oSun;
};

class TTERRAINSHADERD3D_API TTerrainMaterialHAL : public TTerrainMaterial
{
    TOSHI_DECLARE_CLASS(TTerrainMaterialHAL)
public:
    TTerrainMaterialHAL();
    virtual ~TTerrainMaterialHAL();
    virtual void SetUVMatrix(TMatrix44* matrix, int stage);
    virtual void PostRender();
    TTerrainShaderHAL* GetShader();

private:
    /* 0x40 */ unsigned int m_unk40;
    /* 0x44 */ unsigned int m_unk44;
    /* 0x48 */ unsigned int m_unk48;
};

class TTERRAINSHADERD3D_API TTerrainMeshHAL : public TTerrainMesh
{
    TOSHI_DECLARE_CLASS(TTerrainMeshHAL)
public:
    TTerrainMeshHAL();
    virtual ~TTerrainMeshHAL();
    virtual bool Render();
    virtual bool RenderDecal(TTerrainDecal* decal);
    virtual void Deallocate();
    TTerrainMaterialHAL* GetMaterial();

private:
    /* 0x60 */ unsigned short m_unk60;
};

class TTerrainShaderHAL : public TTerrainShader
{
    TOSHI_DECLARE_CLASS(TTerrainShaderHAL)
public:
    TTerrainShaderHAL();
    virtual ~TTerrainShaderHAL();
    virtual TRenderD3DInterface* GetRenderer() const;
    virtual unsigned int GetNumRendPackets();
    virtual TTerrainMaterial* CreateMaterial(const char* name);
    virtual TTerrainMesh* CreateMesh(const char* name);
    virtual void ClearEnvMap(unsigned int colour);
    virtual void SetSkySize(unsigned int sizeX, unsigned int sizeZ, float scaleX, float scaleZ);
    virtual void SetWaterSize(unsigned int sizeX, unsigned int sizeZ, float scaleX, float scaleZ);
    virtual bool IsCapableHighEndTerrain();
    virtual bool IsCapableTerrainDetailPass();
    virtual bool IsCapableHighEndWater();
    virtual bool IsCapableGrass();
    virtual void EnableHighEndTerrain(bool enable);
    virtual void EnableTerrainDetailPass(bool enable);
    virtual void EnableHighEndWater(bool enable);
    virtual bool Validate();
    virtual void Invalidate();
    virtual bool Create();
    virtual void Flush();
    virtual void Render(TRenderPacket* packet);
    virtual bool OnResetDevice();
    IDirect3DTexture8* GetTerrainTexture();
    void GetBlendMinMax();
    bool GetTexAddrCaps();
    void RenderWater();
    virtual bool IsHighEndWater();
    virtual bool IsTerrainDetailPass();
    virtual bool IsHighEndTerrain();
    virtual TAtmosphere* GetAtmosphere();
    virtual TSun* GetSun();
    virtual float GetScatteringFar();
    virtual float GetScatteringNear();
    virtual float GetReflectance();
    virtual float GetHG();
    virtual float GetInscatteringMult();
    virtual float GetBetaMieMult();
    virtual float GetBetaRayMult();
    virtual float GetSunIntensity();
    virtual float GetSunTheta();
    virtual float GetDropletMaxSize();
    virtual float GetDropletMinSize();
    virtual float GetWindY();
    virtual float GetWindX();
    virtual float GetDropletFreq();
    virtual void SetScatteringFar(float scattering);
    virtual void SetScatteringNear(float scattering);
    virtual void SetReflectance(float reflectance);
    virtual void SetWindY(float wind);
    virtual void SetWindX(float wind);
    virtual void SetDropletFreq(float frequency);
    unsigned long GetPixelShaderHandle();
    unsigned long GetVertexShaderHandle();
    virtual void SetWaterHeight(float height);
    virtual void SetGrassModulateScale(float scale);
    virtual void OnDestroy();
    bool IsVolumeTextureMipping() const;
    virtual TTerrainMaterial* CreateDecalMaterial(const char* name);
    virtual TOrderTable* GetOrderTable();
    virtual void SetHG(float g);
    virtual void SetInscatteringMult(float multiplier);
    virtual void SetBetaMieMult(float multiplier);
    virtual void SetBetaRayMult(float multiplier);
    virtual void SetSunIntensity(float intensity);
    virtual void SetSunTheta(float theta);
    virtual void SetDropletMinMaxSize(float minSize, float maxSize);
    virtual void SetSkyBlend(int from, int to, float blend);
    virtual void SetSkyTex(int index, IDirect3DTexture8* texture);
    virtual void SetLightColours(TVector3& first, TVector3& second);

private:
    void DelVertexShader(unsigned long* shader);
    void DelPixelShader(unsigned long* shader);
    void CreateShaders();
    bool CreateTerrainTextureRenderTargets();
    bool CreateWaterMesh(bool highEnd);
    bool InitSkyMesh(unsigned int sizeX, unsigned int sizeZ, float scaleX, float scaleZ, bool highEnd, unsigned int& vertexBuffer, unsigned int& indexBuffer);
    void SetOffsets(int type);
    void SetOffsets_NearestNeighbors();
    void SetOffsets_Blur();
    void SetOffsets_Step2();
    void SetOffsets_Step1();
    void SetOffsets_ZeroOffsets();

    /* 0x030 */ unsigned char m_unk30[0x30];
    /* 0x060 */ TTerrainInterface* m_pTerrain;
    /* 0x064 */ unsigned char m_unk64[0xC];
    /* 0x070 */ unsigned long m_dwVertexShader;
    /* 0x074 */ unsigned char m_unk74[8];
    /* 0x07C */ unsigned long m_dwPixelShader;
    /* 0x80 */ int m_unk80;
    /* 0x84 */ int m_unk84;
    /* 0x88 */ int m_unk88;
    /* 0x08C */ TOrderTable m_oOrderTable;
    /* 0x0CC */ unsigned char m_unkCC[0x138];
    /* 0x204 */ IDirect3DTexture8* m_pLowEndTerrainTexture;      // name: caller (GetTerrainTexture)
    /* 0x208 */ unsigned char m_unk208[0x98];
    /* 0x2A0 */ unsigned int m_uiEnvMapColour;                   // name: caller (ClearEnvMap)
    /* 0x2A4 */ unsigned char m_unk2A4[0x8];
    /* 0x2AC */ bool m_bLowEndGrass;                             // name: guess (IsCapableGrass without the high end terrain)
    /* 0x2AD */ unsigned char m_unk2AD[0xB];
    /* 0x2B8 */ bool m_bHighEndTerrain;
    /* 0x2B9 */ bool m_bHighEndWater;
    /* 0x2BA */ bool m_bTerrainDetailPass;
    /* 0x2BC */ TVector3 m_oLightColour;
    /* 0x2C8 */ TVector3 m_oSecondLightColour;
    /* 0x2D4 */ float m_fGrassModulateScale;
    /* 0x2D8 */ int m_unk2D8;
    /* 0x2DC */ int m_unk2DC;
    /* 0x2E0 */ int m_unk2E0;
    /* 0x2E4 */ unsigned char m_unk2E4[0x4];
    /* 0x2E8 */ int m_unk2E8;
    /* 0x2EC */ int m_unk2EC;
    /* 0x2F0 */ int m_unk2F0;
    /* 0x2F4 */ unsigned char m_unk2F4[0x4];
    /* 0x2F8 */ int m_unk2F8;
    /* 0x2FC */ int m_unk2FC;
    /* 0x300 */ int m_unk300;
    /* 0x304 */ IDirect3DSurface8* m_pRenderTarget;              // names: caller (OnResetDevice)
    /* 0x308 */ IDirect3DSurface8* m_pDepthStencilSurface;
    /* 0x30C */ int m_unk30C;
    /* 0x310 */ int m_unk310;
    /* 0x314 */ int m_unk314;
    /* 0x318 */ int m_unk318;
    /* 0x31C */ int m_unk31C;
    /* 0x320 */ IDirect3DSurface8* m_apEnvMapSurfaces[5];        // name: caller (ClearEnvMap)
    /* 0x334 */ int m_unk334;
    /* 0x338 */ IDirect3DTexture8* m_pTerrainTexture;
    /* 0x33C */ int m_unk33C;
    /* 0x340 */ int m_unk340;
    /* 0x344 */ int m_unk344;
    /* 0x348 */ int m_unk348;
    /* 0x34C */ int m_unk34C;
    /* 0x350 */ int m_unk350;
    /* 0x354 */ int m_unk354;
    /* 0x358 */ int m_unk358;
    /* 0x35C */ int m_unk35C;
    /* 0x360 */ int m_unk360;
    /* 0x364 */ int m_unk364;
    /* 0x368 */ int m_unk368;
    /* 0x36C */ int m_unk36C;
    /* 0x370 */ int m_unk370;
    /* 0x374 */ int m_unk374;
    /* 0x378 */ int m_unk378;
    /* 0x37C */ int m_unk37C;
    /* 0x380 */ float m_unk380;
    /* 0x384 */ int m_unk384;
    /* 0x388 */ int m_unk388;
    /* 0x38C */ int m_unk38C;
    /* 0x390 */ float m_fWindY;
    /* 0x394 */ float m_fWindX;
    /* 0x398 */ float m_fDropletFreq;
    /* 0x39C */ float m_fDropletMinSize;
    /* 0x3A0 */ float m_fDropletMaxSize;
    /* 0x3A4 */ int m_unk3A4;
    /* 0x3A8 */ int m_unk3A8;
    /* 0x3AC */ int m_unk3AC;
    /* 0x3B0 */ bool m_bVolumeTextureMipping;
    /* 0x3B1 */ unsigned char m_unk3B1;
    /* 0x3B2 */ unsigned char m_unk3B2[0x2];
    /* 0x3B4 */ int m_unk3B4;
    /* 0x3B8 */ int m_unk3B8;
    /* 0x3BC */ int m_unk3BC;
    /* 0x3C0 */ int m_unk3C0;
    /* 0x3C4 */ unsigned char m_unk3C4[0x40];
    /* 0x404 */ float m_aafOffsets[5][16];                       // name: caller (SetOffsets), one set of four constants for each type
    /* 0x544 */ float m_unk544;
    /* 0x548 */ float m_unk548;
    /* 0x54C */ float m_unk54C;
    /* 0x550 */ float m_unk550;
    /* 0x554 */ int m_unk554;
    /* 0x558 */ int m_unk558;
    /* 0x55C */ unsigned int m_unk55C;
    /* 0x560 */ unsigned int m_unk560;
    /* 0x564 */ unsigned int m_unk564;
    /* 0x568 */ unsigned int m_unk568;
    /* 0x56C */ float m_unk56C;
    /* 0x570 */ float m_unk570;
    /* 0x574 */ IDirect3DTexture8* m_apSkyTextures[5];     // count: room before the next member
    /* 0x588 */ int m_iSkyBlendFrom;
    /* 0x58C */ int m_iSkyBlendTo;
    /* 0x590 */ float m_fSkyBlend;
    /* 0x594 */ short m_unk594;
    /* 0x596 */ short m_unk596;
    /* 0x598 */ short m_unk598;
    /* 0x59A */ short m_unk59A;
    /* 0x59C */ unsigned int m_unk59C;
    /* 0x5A0 */ unsigned int m_unk5A0;
    /* 0x5A4 */ float m_unk5A4;
    /* 0x5A8 */ float m_unk5A8;
    /* 0x5AC */ float m_unk5AC;
    /* 0x5B0 */ float m_unk5B0;
    /* 0x5B4 */ float m_unk5B4;
    /* 0x5B8 */ unsigned int m_unk5B8;
    /* 0x5BC */ float m_unk5BC;
    /* 0x5C0 */ float m_unk5C0;

    static TAtmosphere ms_oAtmosphere;
    static TSun ms_oSun;
    static float ms_fScatteringFar;
    static float ms_fScatteringNear;
    static float ms_fReflectance;
    static float ms_fHG;
    static float ms_fInscatteringMult;
    static float ms_fBetaMieMult;
    static float ms_fBetaRayMult;
    static float ms_fSunIntensity;
    static float ms_fSunTheta;
};

class TTERRAINSHADERD3D_API TWaterMaterialHAL : public TWaterMaterial
{
    TOSHI_DECLARE_CLASS(TWaterMaterialHAL)
public:
    TWaterMaterialHAL();
    virtual ~TWaterMaterialHAL();
    virtual void PostRender();
    virtual void PreRender();
    TWaterShaderHAL* GetShader();

private:
    /* 0x40 */ unsigned int m_unk40;
    /* 0x44 */ unsigned int m_unk44;
    /* 0x48 */ unsigned int m_unk48;
};

class TTERRAINSHADERD3D_API TWaterMeshHAL : public TWaterMesh
{
    TOSHI_DECLARE_CLASS(TWaterMeshHAL)
public:
    class TLockBuffer;

    TWaterMeshHAL();
    virtual ~TWaterMeshHAL();

    virtual bool ComputeHeightStream();
    virtual bool Render();
    virtual void Unlock(unsigned int numVertices, unsigned int numIndices);
    virtual bool Lock(TLockBuffer* buffer);
    virtual void Deallocate();
    virtual bool Allocate();
    TVector4& GetAverageWorldspaceCentre();
    TWaterMaterialHAL* GetMaterial();
    TWaterShaderHAL* GetShader();

private:
    /* 0x4C */ TVector4 m_oAverageWorldspaceCentre;
    /* 0x5C */ unsigned int m_unk5C;
    /* 0x60 */ unsigned int m_unk60;
    /* 0x64 */ unsigned int m_unk64;
    /* 0x68 */ unsigned int m_unk68;
};

class TTERRAINSHADERD3D_API TWaterShaderHAL : public TWaterShader
{
    TOSHI_DECLARE_CLASS(TWaterShaderHAL)
public:
    TWaterShaderHAL();
    virtual ~TWaterShaderHAL();
    virtual bool Validate();
    virtual void Invalidate();
    virtual bool Create(TTerrainInterface* terrain);
    virtual void Flush();
    virtual void SetSun(TVector3& direction);
    virtual void SetAmbient(TVector3& colour);
    virtual float GetReflectance();
    virtual float GetHG();
    virtual float GetInscatteringMult();
    virtual float GetBetaMieMult();
    virtual float GetBetaRayMult();
    virtual float GetSunIntensity();
    virtual float GetSunTheta();
    virtual void SetReflectance(float reflectance);
    virtual void Render(TRenderPacket* packet);
    virtual bool Render();
    virtual void SetLightColours(TVector3& first, TVector3& second);
    TRenderD3DInterface* GetRenderer() const;
    virtual void SetHG(float g);
    virtual void SetInscatteringMult(float multiplier);
    virtual void SetBetaMieMult(float multiplier);
    virtual void SetBetaRayMult(float multiplier);
    virtual void SetSunIntensity(float intensity);
    virtual void SetSunTheta(float theta);
    virtual void OnDestroy();
    virtual TWaterMesh* CreateMesh(const char* name);

private:
    static float ms_fReflectance;
    static float ms_fHG;
    static float ms_fInscatteringMult;
    static float ms_fBetaMieMult;
    static float ms_fBetaRayMult;
    static float ms_fSunIntensity;
    static float ms_fSunTheta;
    // the water shader's own sky model (not exported; named after the terrain shader's)
    static TAtmosphere ms_oAtmosphere;
    static TSun ms_oSun;
};

} // namespace Toshi
#endif
