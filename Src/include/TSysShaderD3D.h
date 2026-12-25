// TSysShaderD3D.dll: the system (untextured/textured primitive) shader, mesh and material.
// Member names follow the exported accessor that reads or writes them.
#ifndef TSYSSHADERD3D_H
#define TSYSSHADERD3D_H
#include "TShader.h"
#include "TOrderTable.h"
#include "TCString.h"

namespace Toshi {

class TRenderD3DInterface;
class TRenderPacket;
class TSysShaderHAL;
class TTerrainShader;

class TSysShader;

class TSysMaterial : public TMaterial
{
public:
    TSysMaterial();
    virtual ~TSysMaterial();
    // the HAL shader sets the shader through the protected base setter
    friend class TSysShaderHAL;

protected:
    /* 0x40 */ unsigned long m_unk40[4];
    /* 0x50 */ unsigned long m_unk50;
    /* 0x54 */ float m_unk54[4];
};

class TSysMesh : public TMesh
{
public:
    TSysMesh();
    virtual ~TSysMesh();
    // the HAL shader sets the shader through the protected base setter
    friend class TSysShaderHAL;

protected:
    /* 0x38 */ unsigned long m_unk38;
    /* 0x3C */ unsigned short m_unk3C;
    /* 0x3E */ unsigned short m_unk3E;
    /* 0x40 */ TCString m_unk40;
    /* 0x48 */ unsigned long m_unk48;
    /* 0x4C */ unsigned long m_unk4C;
    /* 0x50 */ unsigned char m_unk50;
    /* 0x51 */ unsigned char m_unk51;
};

class TSysShader : public TShader
{
public:
    TSysShader();
    virtual ~TSysShader();
};

class TSysMaterialHAL : public TSysMaterial
{
    TOSHI_DECLARE_CLASS(TSysMaterialHAL)
public:
    TSysMaterialHAL();
    virtual ~TSysMaterialHAL();
    virtual void PostRender();
    TSysShaderHAL* GetShader();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) TRenderD3DInterface* GetRenderer() const
    {
        return (TRenderD3DInterface*)m_pRenderer;
    }
};

class TSysMeshHAL : public TSysMesh
{
    TOSHI_DECLARE_CLASS(TSysMeshHAL)
public:
    TSysMeshHAL();
    virtual ~TSysMeshHAL();
    virtual bool Render();
    unsigned long GetZBias();
    virtual void SetZBias(int zBias);
    TSysMaterialHAL* GetMaterial();
    TSysShaderHAL* GetShader();

private:
    /* 0x54 */ unsigned long m_ulZBias;
};

class TSysShaderHAL : public TSysShader
{
    TOSHI_DECLARE_CLASS(TSysShaderHAL)
public:
    TSysShaderHAL();
    virtual ~TSysShaderHAL();
    virtual bool Validate();
    virtual void Invalidate();
    virtual void Render(TRenderPacket* packet);
    virtual bool OnResetDevice();
    virtual bool OnLostDevice();
    unsigned long GetVertexShaderHandle();
    virtual void OnDestroy();
    virtual bool IsLightScattering();
    TOrderTable* GetOrderTable();
    virtual bool Create();
    virtual void SetLightScattering(bool enable);
    virtual TSysMaterial* CreateMaterial(const char* name);
    virtual TSysMesh* CreateMesh(const char* name);
    void EnableHighEnd(bool enable);
    bool IsCapableHighEnd();
    bool IsCapableLightScattering();

private:
    TTerrainShader* GetTerrainShader();

    /* 0x30 */ unsigned long m_dwVertexShader;
    /* 0x34 */ unsigned long m_dwScatteringPixelShader;   // name: string (light scattering pixel shader)
    /* 0x38 */ unsigned long m_dwScatteringVertexShader;  // name: string (light scattering vertex shader)
    /* 0x3C */ bool m_bHighEnd;                           // name: caller (EnableHighEnd)
    /* 0x3D */ bool m_bLightScattering;
    /* 0x40 */ TOrderTable m_oOrderTable;
    /* 0x80 */ TTerrainShader* m_pTerrainShader;
};

} // namespace Toshi
#endif
