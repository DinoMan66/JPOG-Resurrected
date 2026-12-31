// TSysShaderD3D.dll: the system (untextured/textured primitive) shader, mesh and material.
// Member names follow the exported accessor that reads or writes them.
#ifndef TSYSSHADERD3D_H
#define TSYSSHADERD3D_H
#include "TSysShader.h"
#include "TOrderTable.h"
#include "TCString.h"

// The mesh and the material are exported whole (their implicit copy constructors are in the export table).
#ifdef TSYSSHADERD3D_EXPORTS
#define TSYSSHADERD3D_API __declspec(dllexport)
#else
#define TSYSSHADERD3D_API
#endif

namespace Toshi {

class TRenderD3DInterface;
class TRenderPacket;
class TSysShaderHAL;
class TTerrainShader;
class TTextureResource;

class TSYSSHADERD3D_API TSysMaterialHAL : public TSysMaterial
{
    TOSHI_DECLARE_CLASS(TSysMaterialHAL)
public:
    TSysMaterialHAL();
    virtual ~TSysMaterialHAL();
    virtual void PreRender();
    virtual void PostRender();
    TSysShaderHAL* GetShader();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) TRenderD3DInterface* GetRenderer() const
    {
        return (TRenderD3DInterface*)m_pRenderer;
    }
};

class TSYSSHADERD3D_API TSysMeshHAL : public TSysMesh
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
    friend class TSysShaderHAL;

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
    virtual void Flush();                                               // slot 10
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
    TRenderD3DInterface* GetRenderer() const;
    void EnableHighEnd(bool enable);
    static const unsigned long SHADERDECL[];
    bool IsCapableHighEnd();
    bool IsCapableLightScattering();

    void SetVertexShaderScatteringConstants();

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
