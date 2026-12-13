// TSysShaderD3D.dll: the system (untextured/textured primitive) shader, mesh and material.
// Member names follow the exported accessor that reads or writes them.
#ifndef TSYSSHADERD3D_H
#define TSYSSHADERD3D_H
#include "TShader.h"
#include "TOrderTable.h"

namespace Toshi {

class TRenderD3DInterface;
class TRenderPacket;
class TSysShaderHAL;

class TSysMaterial : public TMaterial
{
};

class TSysMesh : public TMesh
{
};

class TSysShader : public TShader
{
};

class TSysMaterialHAL : public TSysMaterial
{
    TOSHI_DECLARE_CLASS(TSysMaterialHAL)
public:
    TSysMaterialHAL();
    TSysShaderHAL* GetShader();
    TRenderD3DInterface* GetRenderer() const;

private:
    /* 0x40 */ unsigned char m_unk40[0x24];
};

class TSysMeshHAL : public TSysMesh
{
    TOSHI_DECLARE_CLASS(TSysMeshHAL)
public:
    TSysMeshHAL();
    virtual bool Render();
    unsigned long GetZBias();
    virtual void SetZBias(int zBias);
    TSysMaterialHAL* GetMaterial();
    TSysShaderHAL* GetShader();

private:
    /* 0x38 */ unsigned char m_unk38[0x1C];
    /* 0x54 */ unsigned long m_ulZBias;
};

class TSysShaderHAL : public TSysShader
{
    TOSHI_DECLARE_CLASS(TSysShaderHAL)
public:
    TSysShaderHAL();
    virtual void Render(TRenderPacket* packet);
    virtual bool OnResetDevice();
    virtual bool OnLostDevice();
    unsigned long GetVertexShaderHandle();
    virtual void OnDestroy();
    virtual bool IsLightScattering();
    TOrderTable* GetOrderTable();

private:
    /* 0x30 */ unsigned long m_dwVertexShader;
    /* 0x34 */ unsigned char m_unk34[9];
    /* 0x3D */ bool m_bLightScattering;
    /* 0x40 */ TOrderTable m_oOrderTable;
    /* 0x80 */ unsigned char m_unk80[4];
};

} // namespace Toshi
#endif
