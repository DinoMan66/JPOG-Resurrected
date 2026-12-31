// Toshi::TSpriteShader: the platform-independent part of the 2D sprite shader (GUI rectangles, lines and text), its material and mesh.
// TSpriteShaderD3D.dll holds the only implementation (TSpriteShaderHAL); PGUIRenderer.dll and the game draw through this class.
// The virtual functions stand in the vtable's order (exported vtable of TSpriteShaderHAL). The functions of this class itself are
// not exported: the names of the slots that TSpriteShaderHAL does not override are guesses from their bodies and callers.
#ifndef TSPRITESHADER_H
#define TSPRITESHADER_H
#include "TNodeList.h"
#include "TShader.h"
#include "TVector.h"
#include "TGUIColour.h"

namespace Toshi {

class TGUIFont;
class TIndexPoolResourceInterface;
class TTextureResource;
class TVertexPoolResourceInterface;
class TWString;

class TSpriteMaterial : public TMaterial
{
public:
    TTextureResource* GetTexture() const { return m_apTextures[0]; }                  // name: caller (Texture::Validate)
    void SetTexture(TTextureResource* texture) { m_apTextures[0] = texture; }        // name: caller (PGUITRTextureFactory::ReplaceTexture)
    TSpriteMaterial();
    virtual ~TSpriteMaterial();
    virtual void vf12(int mode);                                            // slot 12
    virtual void vf13(int mode);                                            // slot 13
    // the HAL shader sets the shader through the protected base setter
    friend class TSpriteShaderHAL;

protected:
    /* 0x40 */ TTextureResource* m_apTextures[1];        // an array: the copy constructor copies it as one (0x38f0)
    /* 0x44 */ unsigned long m_unk44;
    /* 0x48 */ unsigned long m_unk48;
};

class TSpriteMesh : public TMesh
{
public:
    TSpriteMesh();
    virtual ~TSpriteMesh();
    // the HAL shader sets the shader through the protected base setter
    friend class TSpriteShaderHAL;

    void f10001f20(TVertexPoolResourceInterface* pool);             // sets the vertex pool
    void f10001f10(TIndexPoolResourceInterface* pool);              // sets the index pool
    TIndexPoolResourceInterface* f10001f30();                       // the index pool
    TVertexPoolResourceInterface* f10001f40();                      // the vertex pool

protected:
    /* 0x38 */ unsigned int m_unk38;
    /* 0x3C */ unsigned short m_unk3C;
    /* 0x3E */ unsigned short m_unk3E;
    /* 0x40 */ TVertexPoolResourceInterface* m_pVertexPool;   // name: caller (TSpriteMeshHAL::Create)
    /* 0x44 */ TIndexPoolResourceInterface* m_pIndexPool;     // name: caller (TSpriteMeshHAL::Create)
    /* 0x48 */ float m_unk48;
    /* 0x4C */ float m_unk4C;
    /* 0x50 */ float m_unk50;
    /* 0x54 */ float m_unk54;
    /* 0x58 */ unsigned long m_unk58;
    /* 0x5C */ unsigned long m_unk5C;
    /* 0x60 */ unsigned long m_unk60;
    /* 0x64 */ unsigned long m_unk64;
};

class TSpriteShader : public TShader
{
public:
    enum CompareFunction { };
    enum BlendOp { };
    enum BlendMode { };

    // A mesh that shares the pools of the shader
    struct MeshNode : public TNodeList<MeshNode>::TNode             // name: guess
    {
        /* 0x0C */ TSpriteMesh* m_pMesh;
    };

    TSpriteShader();
    virtual ~TSpriteShader();
    virtual bool Create();                                                          // slot 3
    virtual void OnDestroy();                                                       // slot 9
    virtual TSpriteMaterial* CreateMaterial(const char* name) = 0;                  // slot 12
    virtual TSpriteMesh* CreateMesh(const char* name) = 0;                          // slot 14 (overloads are laid out in reverse order)
    virtual TSpriteMesh* CreateMesh(int count, int& stride) = 0;                    // slot 13
    virtual void SetAlphaTestEnabled(bool enable) = 0;                              // slot 15
    virtual void SetAlphaBlendEnabled(bool enable) = 0;                             // slot 16
    virtual void SetDepthWriteEnabled(bool enable) = 0;                             // slot 17
    virtual void SetDepthReadEnabled(bool enable) = 0;                              // slot 18
    virtual void SetClipEnabled(bool enable) = 0;                                   // slot 19
    virtual void vf20(bool enable);                                                 // slot 20 sets bit 5 of the flags
    virtual void SetAlphaTest(CompareFunction function, float reference) = 0;       // slot 21
    virtual void SetAlphaBlendMode(BlendMode source, BlendMode destination) = 0;    // slot 22
    virtual void SetAlphaBlendOp(BlendOp operation) = 0;                            // slot 23
    virtual void SetDepthTest(CompareFunction function) = 0;                        // slot 24
    virtual void SetMaterial(TSpriteMaterial* material);                            // slot 25
    virtual void SetColour(const TGUIColour& colour);                               // slot 26
    virtual void SetFont(TGUIFont* font);                                           // slot 27
    virtual void SetClip(TVector2 topLeft, TVector2 bottomRight) = 0;               // slot 28
    virtual void SetModulateColour(const TVector4& colour);                         // slot 29 name: caller (PopModulateColour)
    virtual void SetAdditiveColour(const TVector4& colour);                         // slot 30 name: caller (PopAdditiveColour)
    virtual void SetTransform(const TMatrix44& transform);                          // slot 31 name: caller (PopTransform)
    virtual void RenderRectangle(float x1, float y1, float x2, float y2, float depth, float u1, float v1, float u2, float v2);  // slot 35
    virtual void RenderRectangle(const TVector2& a, const TVector2& b, const TVector2& c, const TVector2& d, float depth);      // slot 34
    virtual void RenderRectangle(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float depth,
                                 float u1, float v1, float u2, float v2);                                                       // slot 33
    virtual void RenderRectangle(const TVector2& a, const TVector2& b, const TVector2& c, const TVector2& d, float depth,
                                 const TVector2& e, const TVector2& f);                                                         // slot 32
    virtual void RenderLine(float x1, float y1, float x2, float y2, float depth);   // slot 37 name: guess (draws with "LineMat")
    virtual void RenderLine(const TVector2& from, const TVector2& to, float depth); // slot 36 name: guess
    virtual void RenderOutlineRectangle(const TVector2& a, const TVector2& b, float depth);     // slot 38 name: guess
    virtual void RenderFilledRectangle(const TVector2& a, const TVector2& b, float depth);      // slot 39 name: guess (draws with "FillMat")
    virtual void RenderString(const TWString& text, const TVector2& position) = 0;  // slot 41
    virtual void RenderString(const TWString& text, const TVector2& position, const TVector2& size, float a, float b) = 0;      // slot 40
    virtual void BeginMeshGeneration();                                             // slot 42
    virtual void EndMeshGeneration();                                               // slot 43

protected:
    /* 0x030 */ unsigned char m_ucFlags;
    /* 0x031 */ unsigned char m_unk31[0x1B];
    /* 0x04C */ TSpriteMaterial* m_pMaterial;
    /* 0x050 */ TGUIColour m_oColour;
    /* 0x054 */ TVector4 m_oModulateColour;
    /* 0x064 */ TVector4 m_oAdditiveColour;
    /* 0x074 */ TGUIFont* m_pFont;
    /* 0x078 */ unsigned char m_unk78[0x10];
    /* 0x088 */ TMatrix44 m_oTransform;
    /* 0x0C8 */ bool m_bStateChanged;               // name: guess (set by SetModulateColour, SetAdditiveColour and SetTransform)
    /* 0x0C9 */ unsigned char m_unkC9[0x3];
    /* 0x0CC */ TNodeList<MeshNode> m_oMeshes;      // names: caller (TSpriteShaderHAL::OnResetDevice)
    /* 0x0DC */ unsigned char m_unkDC[0x4];
    /* 0x0E0 */ unsigned char m_oVertexLock[0x28];  // the vertex pool's lock buffer
    /* 0x108 */ unsigned char m_oIndexLock[8];      // the index pool's lock buffer
    /* 0x110 */ int m_iNumIndices;                  // name: caller (EndMeshGeneration unlocks the index pool with it)
    /* 0x114 */ int m_iNumVertices;                 // name: caller (EndMeshGeneration unlocks the vertex pool with it)
    /* 0x118 */ TSpriteMaterial* m_pLineMaterial;   // name: string ("LineMat")
    /* 0x11C */ TSpriteMaterial* m_pFillMaterial;   // name: string ("FillMat")
    /* 0x120 */ unsigned int m_uiMeshFlags;         // names: caller (TSpriteShaderHAL::OnResetDevice); the flags are those of TSysMesh
    /* 0x124 */ unsigned short m_usMaxVertices;
    /* 0x126 */ unsigned short m_usMaxIndices;
};

} // namespace Toshi
#endif
