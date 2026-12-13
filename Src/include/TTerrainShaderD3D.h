// The terrain, grass and water shaders of TTerrainShaderD3D.dll (accessors and empty overrides).
// Member names follow the exported accessor that reads or writes them.
#ifndef TTERRAINSHADERD3D_H
#define TTERRAINSHADERD3D_H
#include "TShader.h"
#include "TVector.h"
#include "TOrderTable.h"

struct IDirect3DVertexBuffer8;

namespace Toshi {

class TRenderD3DInterface;
class TTerrainDecal;
class TTerrainMaterial;
class TAtmosphere;
class TSun;
class TGrassShaderHAL;
class TTerrainShaderHAL;
class TWaterShaderHAL;

class TGrassMaterialHAL : public TMaterial
{
    TOSHI_DECLARE_CLASS(TGrassMaterialHAL)
public:
    TGrassShaderHAL* GetShader();
    TRenderD3DInterface* GetRenderer() const;
};

class TGrassMeshHAL : public TMesh
{
    TOSHI_DECLARE_CLASS(TGrassMeshHAL)
public:
    IDirect3DVertexBuffer8* GetDynamicVertexBuffer();
    TVector3& GetAverageWorldspaceCentre();
    TGrassMaterialHAL* GetMaterial();
    TGrassShaderHAL* GetShader();

private:
    /* 0x38 */ unsigned char m_unk38[0x14];
    /* 0x4C */ TVector3 m_oAverageWorldspaceCentre;
    /* 0x58 */ IDirect3DVertexBuffer8* m_pDynamicVertexBuffer;
};

class TGrassShaderHAL : public TShader
{
    TOSHI_DECLARE_CLASS(TGrassShaderHAL)
public:
    virtual bool OnResetDevice();
    virtual bool OnLostDevice();
    unsigned long GetVertexShaderHandle();
    virtual bool IsGrass();
    virtual float GetAlphaFar();
    virtual float GetAlphaNear();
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

private:
    /* 0x30 */ unsigned char m_unk30[0x34];
    /* 0x64 */ unsigned long m_dwVertexShader;
    /* 0x68 */ unsigned long m_dwPixelShader;
    /* 0x6C */ TOrderTable m_oOrderTable;
    /* 0xAC */ unsigned char m_unkAC[0x20];
    /* 0xCC */ float m_fAlphaNear;
    /* 0xD0 */ float m_fAlphaFar;
    /* 0xD4 */ unsigned char m_unkD4[0xC];
    /* 0xE0 */ bool m_bGrass;
    /* 0xE1 */ bool m_bHighEndGrass;
    /* 0xE2 */ bool m_bLightScattering;
    /* 0xE4 */ unsigned char m_unkE4[8];
    /* 0xEC */ TVector2* m_pType1Centres;

    static float ms_fReflectance;
    static float ms_fHG;
    static float ms_fInscatteringMult;
    static float ms_fBetaMieMult;
    static float ms_fBetaRayMult;
    static float ms_fSunIntensity;
    static float ms_fSunTheta;
};

class TTerrainMaterialHAL : public TMaterial
{
    TOSHI_DECLARE_CLASS(TTerrainMaterialHAL)
public:
    virtual void SetUVMatrix(TMatrix44* matrix, int stage);
    TTerrainShaderHAL* GetShader();
};

class TTerrainMeshHAL : public TMesh
{
    TOSHI_DECLARE_CLASS(TTerrainMeshHAL)
public:
    virtual bool RenderDecal(TTerrainDecal* decal);
    TTerrainMaterialHAL* GetMaterial();
};

class TTerrainShaderHAL : public TShader
{
    TOSHI_DECLARE_CLASS(TTerrainShaderHAL)
public:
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

private:
    void SetOffsets(int type);
    void SetOffsets_NearestNeighbors();
    void SetOffsets_Blur();
    void SetOffsets_Step2();
    void SetOffsets_Step1();
    void SetOffsets_ZeroOffsets();

    /* 0x030 */ unsigned char m_unk30[0x40];
    /* 0x070 */ unsigned long m_dwVertexShader;
    /* 0x074 */ unsigned char m_unk74[8];
    /* 0x07C */ unsigned long m_dwPixelShader;
    /* 0x080 */ unsigned char m_unk80[0xC];
    /* 0x08C */ TOrderTable m_oOrderTable;
    /* 0x0CC */ unsigned char m_unkCC[0x1EC];
    /* 0x2B8 */ bool m_bHighEndTerrain;
    /* 0x2B9 */ bool m_bHighEndWater;
    /* 0x2BA */ bool m_bTerrainDetailPass;
    /* 0x2BC */ unsigned char m_unk2BC[0x18];
    /* 0x2D4 */ float m_fGrassModulateScale;
    /* 0x2D8 */ unsigned char m_unk2D8[0xB8];
    /* 0x390 */ float m_fWindY;
    /* 0x394 */ float m_fWindX;
    /* 0x398 */ float m_fDropletFreq;
    /* 0x39C */ float m_fDropletMinSize;
    /* 0x3A0 */ float m_fDropletMaxSize;
    /* 0x3A4 */ unsigned char m_unk3A4[0xC];
    /* 0x3B0 */ bool m_bVolumeTextureMipping;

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

class TWaterMaterialHAL : public TMaterial
{
    TOSHI_DECLARE_CLASS(TWaterMaterialHAL)
public:
    virtual ~TWaterMaterialHAL();
    virtual void PostRender();
    virtual void PreRender();
    TWaterShaderHAL* GetShader();
};

class TWaterMeshHAL : public TMesh
{
    TOSHI_DECLARE_CLASS(TWaterMeshHAL)
public:
    class LockBuffer;

    virtual bool ComputeHeightStream();
    virtual bool Render();
    virtual void Unlock(unsigned int numVertices, unsigned int numIndices);
    virtual bool Lock(LockBuffer* buffer);
    virtual void Deallocate();
    virtual bool Allocate();
    TVector4& GetAverageWorldspaceCentre();
    TWaterMaterialHAL* GetMaterial();
    TWaterShaderHAL* GetShader();

private:
    /* 0x38 */ unsigned char m_unk38[0x14];
    /* 0x4C */ TVector4 m_oAverageWorldspaceCentre;
};

class TWaterShaderHAL : public TShader
{
    TOSHI_DECLARE_CLASS(TWaterShaderHAL)
public:
    virtual ~TWaterShaderHAL();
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

private:
    static float ms_fReflectance;
    static float ms_fHG;
    static float ms_fInscatteringMult;
    static float ms_fBetaMieMult;
    static float ms_fBetaRayMult;
    static float ms_fSunIntensity;
    static float ms_fSunTheta;
};

} // namespace Toshi
#endif
