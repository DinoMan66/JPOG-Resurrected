// TSkinShaderD3D.dll: the skinned-model shader, mesh and material.
// Member names follow the exported accessor that reads or writes them.
#ifndef TSKINSHADERD3D_H
#define TSKINSHADERD3D_H
#include "TShader.h"
#include "TOrderTable.h"
#include "TAtmosphere.h"

namespace Toshi {

class TRenderD3DInterface;
class TRenderPacket;
class TSkinShaderHAL;

class TSkinMaterial : public TMaterial
{
};

class TSkinMesh : public TMesh
{
};

class TSkinShader : public TShader
{
};

class TSkinMaterialHAL : public TSkinMaterial
{
    TOSHI_DECLARE_CLASS(TSkinMaterialHAL)
public:
    TSkinMaterialHAL();
    TSkinShaderHAL* GetShader();
    TRenderD3DInterface* GetRenderer() const;

private:
    /* 0x40 */ unsigned char m_unk40[0x18];
};

class TSkinMeshHAL : public TSkinMesh
{
    TOSHI_DECLARE_CLASS(TSkinMeshHAL)
public:
    TSkinMeshHAL();
    virtual bool Render();
    TSkinMaterialHAL* GetMaterial();
    TSkinShaderHAL* GetShader();

private:
    /* 0x38 */ unsigned char m_unk38[0x14];
};

class TSkinShaderHAL : public TSkinShader
{
    TOSHI_DECLARE_CLASS(TSkinShaderHAL)
public:
    TSkinShaderHAL();
    virtual void Render(TRenderPacket* packet);
    virtual bool Create();
    unsigned long GetVertexShaderHandle();
    virtual bool OnResetDevice();
    virtual bool OnLostDevice();
    virtual void SetTextureAlphasDirect(unsigned int textureAlphas);
    virtual unsigned int SetTextureStages(int stage0, int stage1, int stage2, int stage3);
    virtual void EnableRenderEnvMap(bool enable);
    virtual void OnDestroy();
    virtual void SetAlphaBlendMaterial(bool enable);
    virtual bool IsHighEndSkinning();
    virtual float GetReflectance();
    virtual float GetHG();
    virtual float GetInscatteringMult();
    virtual float GetBetaMieMult();
    virtual float GetBetaRayMult();
    virtual float GetSunIntensity();
    virtual float GetSunTheta();
    virtual void SetReflectance(float value);
    virtual void SetHG(float value);
    virtual void SetInscatteringMult(float value);
    virtual void SetBetaMieMult(float value);
    virtual void SetBetaRayMult(float value);
    virtual void SetSunIntensity(float value);
    virtual void SetSunTheta(float value);
    unsigned long GetPixelShaderHandle();
    void SetCurAlphaRef(unsigned long alphaRef);
    virtual bool IsEnableRenderEnvMap();
    TOrderTable* GetOrderTable();
    virtual bool IsAlphaBlendMaterial();
    virtual bool IsLightScattering();

protected:
    float QuickExp(float x);

private:
    /* 0x30 */ unsigned char m_unk30[4];
    /* 0x34 */ unsigned int m_uiTextureAlphas;
    /* 0x38 */ unsigned char m_unk38[0x1C];
    /* 0x54 */ unsigned long m_dwPixelShader;
    /* 0x58 */ unsigned long m_dwVertexShader;
    /* 0x5C */ unsigned char m_unk5C[0xC];
    /* 0x68 */ unsigned long m_dwCurAlphaRef;
    /* 0x6C */ bool m_bRenderEnvMap;
    /* 0x70 */ TOrderTable m_oOrderTable;
    /* 0xB0 */ bool m_bHighEndSkinning;
    /* 0xB1 */ bool m_bLightScattering;
    /* 0xB2 */ bool m_bAlphaBlendMaterial;
    /* 0xB4 */ unsigned char m_unkB4[0xC];

    static TSun ms_oSun;
    static TAtmosphere ms_oAtmosphere;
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
