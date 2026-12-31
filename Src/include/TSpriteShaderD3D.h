// TSpriteShaderD3D.dll: the 2D sprite shader (GUI rectangles and text), its mesh and material.
// Member names follow the exported accessor that reads or writes them.
#ifndef TSPRITESHADERD3D_H
#define TSPRITESHADERD3D_H
#include "TShader.h"
#include "TSpriteShader.h"
#include "TVector.h"

// The mesh and the material are exported whole (their implicit copy constructors are in the export table).
#ifdef TSPRITESHADERD3D_EXPORTS
#define TSPRITESHADERD3D_API __declspec(dllexport)
#else
#define TSPRITESHADERD3D_API
#endif

namespace Toshi {

class TRenderD3DInterface;
class TRenderPacket;
class TVertexPoolResourceInterface;
class TIndexPoolResourceInterface;
class TWString;
class TSpriteShaderHAL;
class TVertexPoolResourceInterface;
class TIndexPoolResourceInterface;

class TSpriteShaderOrderTable
{
public:
    TSpriteShaderOrderTable(TSpriteShaderHAL* shader, unsigned int numMaterials, unsigned int maxRenderPackets);
    ~TSpriteShaderOrderTable();
    TRenderPacket* AllocRenderPacket();
    void Render();
    unsigned int GetNumRendPackets();
    unsigned int GetMaxRendPackets();
    TSpriteShaderHAL* GetShader();

private:
    /* 0x00 */ TSpriteShaderHAL* m_pShader;           // name: caller (constructor argument)
    /* 0x04 */ unsigned int m_uiMaxRenderPackets;
    /* 0x08 */ unsigned int m_uiNumRenderPackets;
    /* 0x0C */ TRenderPacket* m_pRenderPackets;       // name: caller (AllocRenderPacket)
};




class TSPRITESHADERD3D_API TSpriteMaterialHAL : public TSpriteMaterial
{
    TOSHI_DECLARE_CLASS(TSpriteMaterialHAL)
public:
    TSpriteMaterialHAL();
    virtual ~TSpriteMaterialHAL();
    virtual void PreRender();
    virtual void PostRender();
    TSpriteShaderHAL* GetShader();
    TRenderD3DInterface* GetRenderer() const;
};

class TSPRITESHADERD3D_API TSpriteMeshHAL : public TSpriteMesh
{
    TOSHI_DECLARE_CLASS(TSpriteMeshHAL)
public:
    TSpriteMeshHAL();
    virtual ~TSpriteMeshHAL();
    virtual bool Render();
    TSpriteMaterialHAL* GetMaterial();
    // In-class inline: Render has it inlined.
    __declspec(dllexport) TSpriteShaderHAL* GetShader() { return (TSpriteShaderHAL*)m_pShader; }
    virtual bool Create(unsigned int maxVertices, unsigned short, unsigned short);

private:
    friend class TSpriteShaderHAL;

    /* 0x68 */ unsigned short m_unk68;
    /* 0x6A */ unsigned short m_usFirstIndex;              // name: function (TSpriteShaderHAL::Render)
};

class TSpriteShaderHAL : public TSpriteShader
{
    TOSHI_DECLARE_CLASS(TSpriteShaderHAL)
public:
    struct BatchHandle;

    TSpriteShaderHAL();
    virtual ~TSpriteShaderHAL();
    virtual void Render(TRenderPacket* packet);
    virtual bool Create();
    virtual bool OnResetDevice();
    virtual void SetFont(TGUIFont* font);
    virtual void SetColour(const TGUIColour& colour);
    virtual void SetMaterial(TSpriteMaterial* material);
    virtual void RenderRectangle(const TVector2& a, const TVector2& b, const TVector2& c, const TVector2& d, float depth);
    virtual void BeginMeshGeneration();
    virtual void EndMeshGeneration();
    unsigned long GetVertexShaderHandle();
    virtual void OnDestroy();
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
    virtual bool Validate();
    virtual void Invalidate();
    virtual void Flush();
    static const unsigned long SHADERDECL[];
    virtual bool OnLostDevice();
    virtual TSpriteMaterial* CreateMaterial(const char* name);
    virtual TSpriteMesh* CreateMesh(const char* name);
    virtual TSpriteMesh* CreateMesh(int count, int& stride);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) TIndexPoolResourceInterface* GetIndexPool()
    {
        return m_pIndexPool;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) TVertexPoolResourceInterface* GetVertexPool()
    {
        return m_pVertexPool;
    }
    // In-class inline: TSpriteMeshHAL::Render has it inlined.
    __declspec(dllexport) TSpriteShaderOrderTable* GetOrderTable() { return &m_oOrderTable; }
    void BatchRenderRectangle(BatchHandle& batch, const TVector2& a, const TVector2& b, float depth,
                              const TVector2& c, const TVector2& d);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) TRenderD3DInterface* GetRenderer() const
    {
        return (TRenderD3DInterface*)m_pRenderer;
    }

protected:
    bool SupportsMipMapLODBias();

private:
    /* 0x128 */ unsigned long m_dwVertexShader;
    /* 0x12C */ bool m_unk12C;
    /* 0x130 */ TSpriteShaderOrderTable m_oOrderTable;
    /* 0x140 */ TVertexPoolResourceInterface* m_pVertexPool;
    /* 0x144 */ TIndexPoolResourceInterface* m_pIndexPool;
    /* 0x148 */ bool m_unk148;
};

} // namespace Toshi
#endif
