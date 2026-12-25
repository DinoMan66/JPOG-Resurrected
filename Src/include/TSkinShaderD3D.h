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
class TTextureResource;
class TSkinShaderHAL;

class TSkinMaterial : public TMaterial
{
public:
    TSkinMaterial();
    virtual ~TSkinMaterial();

    virtual void vf12(unsigned long value);                             // slot 12 (passes its argument to slot 13)
    virtual void vf13(unsigned long value);                             // slot 13 (stores it and sets flag 2)

protected:
    /* 0x40 */ TTextureResource* m_apTextures[4];
    /* 0x50 */ unsigned long m_unk50;
};

class TSkinMesh : public TMesh
{
public:
    TSkinMesh();
    virtual ~TSkinMesh();
    // the HAL shader sets the shader through the protected base setter
    friend class TSkinShaderHAL;

protected:
    /* 0x38 */ unsigned long m_unk38;
    /* 0x3C */ unsigned short m_unk3C;
    /* 0x3E */ unsigned short m_unk3E;
    /* 0x40 */ unsigned long m_unk40;
    /* 0x44 */ unsigned long m_unk44;
    /* 0x48 */ unsigned long m_unk48;
};

class TSkinShader : public TShader                                     // 0x44
{
public:
    TSkinShader();
    virtual ~TSkinShader();

    virtual void SetSunTheta(float value) {}                            // slot 12
    virtual void SetSunIntensity(float value) {}                        // slot 13
    virtual void SetBetaRayMult(float value) {}                         // slot 14
    virtual void SetBetaMieMult(float value) {}                         // slot 15
    virtual void SetInscatteringMult(float value) {}                    // slot 16
    virtual void SetHG(float value) {}                                  // slot 17
    virtual void SetReflectance(float value) {}                         // slot 18
    virtual float GetSunTheta() { return 0.0f; }                        // slot 19
    virtual float GetSunIntensity() { return 0.0f; }                    // slot 20
    virtual float GetBetaRayMult() { return 0.0f; }                     // slot 21
    virtual float GetBetaMieMult() { return 0.0f; }                     // slot 22
    virtual float GetInscatteringMult() { return 0.0f; }                // slot 23
    virtual float GetHG() { return 0.0f; }                              // slot 24
    virtual float GetReflectance() { return 0.0f; }                     // slot 25
    virtual void EnableRenderEnvMap(bool enable) {}                     // slot 26
    virtual bool IsHighEndSkinning() { return true; }                   // slot 27
    virtual void EnableHighEndSkinning(bool enable) {}                  // slot 28
    virtual bool IsCapableHighEndSkinning() { return true; }            // slot 29
    virtual bool IsLightScattering() { return false; }                  // slot 30
    virtual void SetLightScattering(bool enable) {}                     // slot 31
    virtual bool IsAlphaBlendMaterial() { return false; }               // slot 32
    virtual void SetAlphaBlendMaterial(bool enable) {}                  // slot 33
    virtual TSkinMaterial* CreateMaterial(const char* name) = 0;        // slot 34
    virtual TSkinMesh* CreateMesh(const char* name) = 0;                // slot 35
    virtual unsigned int SetTextureStages(int stage0, int stage1, int stage2, int stage3) { return m_uiTextureStages; } // slot 36
    virtual unsigned int SetTextureAlphas(unsigned char alpha0, unsigned char alpha1, unsigned char alpha2, unsigned char alpha3) { return m_uiTextureAlphas; } // slot 37
    virtual void SetTextureAlphasDirect(unsigned int textureAlphas) { m_uiTextureAlphas = textureAlphas; } // slot 38

protected:
    /* 0x30 */ unsigned int m_uiTextureStages;                // set by SetTextureStages
    /* 0x34 */ unsigned int m_uiTextureAlphas;
    /* 0x38 */ float        m_unk38;
    /* 0x3C */ float        m_unk3C;
    /* 0x40 */ float        m_unk40;
};

class TSkinMaterialHAL : public TSkinMaterial
{
    TOSHI_DECLARE_CLASS(TSkinMaterialHAL)
public:
    TSkinMaterialHAL();
    virtual ~TSkinMaterialHAL();
    virtual void PostRender();
    virtual void InitAlphaMaterial();                                   // slot 14
    // the shader sets itself through the protected base setter and fills in the alpha material
    friend class TSkinShaderHAL;
    TSkinShaderHAL* GetShader();
    TRenderD3DInterface* GetRenderer() const;

private:
    /* 0x54 */ TSkinMaterialHAL* m_pAlphaMaterial;             // name: caller (InitAlphaMaterial)
};

class TSkinMeshHAL : public TSkinMesh
{
    TOSHI_DECLARE_CLASS(TSkinMeshHAL)
public:
    TSkinMeshHAL();
    virtual ~TSkinMeshHAL();
    virtual bool Render();
    TSkinMaterialHAL* GetMaterial();
    TSkinShaderHAL* GetShader();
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
    // inline: TSkinMaterialHAL::PostRender writes +0x68 directly
    __declspec(dllexport) void SetCurAlphaRef(unsigned long alphaRef) { m_dwCurAlphaRef = alphaRef; }
    virtual bool IsCapableScattering();                       // slot 39
    virtual bool IsEnableRenderEnvMap();                      // slot 40
    TOrderTable* GetOrderTable();
    virtual bool IsAlphaBlendMaterial();
    virtual bool IsLightScattering();
    virtual TSkinMesh* CreateMesh(const char* name);
    virtual void EnableHighEndSkinning(bool enable);
    virtual bool IsCapableHighEndSkinning();
    virtual void SetLightScattering(bool enable);
    virtual TSkinMaterial* CreateMaterial(const char* name);
    TRenderD3DInterface* GetRenderer() const;

protected:
    float QuickExp(float x);

private:
    void GetBlendMinMax();

    /* 0x44 */ unsigned char m_unk44[0x10];                   // a node list (its nodes' type is not known yet)
    /* 0x54 */ unsigned long m_dwPixelShader;
    /* 0x58 */ unsigned long m_dwVertexShader;
    /* 0x5C */ unsigned char m_unk5C[0xC];
    /* 0x68 */ unsigned long m_dwCurAlphaRef;
    /* 0x6C */ bool m_bRenderEnvMap;
    /* 0x70 */ TOrderTable m_oOrderTable;
    /* 0xB0 */ bool m_bHighEndSkinning;
    /* 0xB1 */ bool m_bLightScattering;
    /* 0xB2 */ bool m_bAlphaBlendMaterial;
    /* 0xB4 */ float m_fBlendMin;                             // name: guess (set by GetBlendMinMax)
    /* 0xB8 */ float m_fBlendMax;                             // name: guess (set by GetBlendMinMax)
    /* 0xBC */ bool m_unkBC;
    /* 0xBD */ bool m_unkBD;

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
