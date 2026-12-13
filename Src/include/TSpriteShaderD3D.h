// TSpriteShaderD3D.dll: the 2D sprite shader (GUI rectangles and text), its mesh and material.
// Member names follow the exported accessor that reads or writes them.
#ifndef TSPRITESHADERD3D_H
#define TSPRITESHADERD3D_H
#include "TShader.h"
#include "TVector.h"

namespace Toshi {

class TRenderD3DInterface;
class TRenderPacket;
class TVertexPoolResourceInterface;
class TIndexPoolResourceInterface;
class TWString;
class TSpriteShaderHAL;

class TSpriteShaderOrderTable
{
public:
    unsigned int GetNumRendPackets();
    unsigned int GetMaxRendPackets();

private:
    /* 0x00 */ unsigned char m_unk00[4];
    /* 0x04 */ unsigned int m_uiMaxRenderPackets;
    /* 0x08 */ unsigned int m_uiNumRenderPackets;
    /* 0x0C */ unsigned char m_unk0C[4];
};

class TSpriteMaterial : public TMaterial
{
};

class TSpriteMesh : public TMesh
{
};

class TSpriteShader : public TShader
{
public:
    enum CompareFunction { };
    enum BlendOp { };
    enum BlendMode { };
};

class TSpriteMaterialHAL : public TSpriteMaterial
{
    TOSHI_DECLARE_CLASS(TSpriteMaterialHAL)
public:
    TSpriteMaterialHAL();
    TSpriteShaderHAL* GetShader();
    TRenderD3DInterface* GetRenderer() const;

private:
    /* 0x40 */ unsigned char m_unk40[0xC];
};

class TSpriteMeshHAL : public TSpriteMesh
{
    TOSHI_DECLARE_CLASS(TSpriteMeshHAL)
public:
    TSpriteMeshHAL();
    virtual bool Render();
    TSpriteMaterialHAL* GetMaterial();
    TSpriteShaderHAL* GetShader();

private:
    /* 0x38 */ unsigned char m_unk38[0x34];
};

class TSpriteShaderHAL : public TSpriteShader
{
    TOSHI_DECLARE_CLASS(TSpriteShaderHAL)
public:
    struct BatchHandle;

    TSpriteShaderHAL();
    virtual void Render(TRenderPacket* packet);
    unsigned long GetVertexShaderHandle();
    virtual void RenderString(const TWString& text, const TVector2& position, const TVector2& size, float a, float b);
    virtual void RenderString(const TWString& text, const TVector2& position);
    virtual void SetClip(TVector2 topLeft, TVector2 bottomRight);
    virtual void SetDepthTest(CompareFunction function);
    virtual void SetAlphaBlendOp(BlendOp operation);
    virtual void SetAlphaBlendMode(BlendMode source, BlendMode destination);
    virtual void SetAlphaTest(CompareFunction function, float reference);
    virtual void SetClipEnabled(bool enable);
    virtual void SetDepthReadEnabled(bool enable);
    virtual void SetDepthWriteEnabled(bool enable);
    virtual void SetAlphaBlendEnabled(bool enable);
    virtual void SetAlphaTestEnabled(bool enable);
    TIndexPoolResourceInterface* GetIndexPool();
    TVertexPoolResourceInterface* GetVertexPool();
    TSpriteShaderOrderTable* GetOrderTable();
    void BatchRenderRectangle(BatchHandle& batch, const TVector2& a, const TVector2& b, float depth,
                              const TVector2& c, const TVector2& d);
    TRenderD3DInterface* GetRenderer() const;

private:
    /* 0x030 */ unsigned char m_unk30[0xF8];
    /* 0x128 */ unsigned long m_dwVertexShader;
    /* 0x12C */ unsigned char m_unk12C[4];
    /* 0x130 */ TSpriteShaderOrderTable m_oOrderTable;
    /* 0x140 */ TVertexPoolResourceInterface* m_pVertexPool;
    /* 0x144 */ TIndexPoolResourceInterface* m_pIndexPool;
    /* 0x148 */ unsigned char m_unk148[4];
};

} // namespace Toshi
#endif
