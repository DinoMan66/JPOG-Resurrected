// TSysShader: the shader for simple textured primitives, with its mesh and its material.  These classes are the same for every
// platform; TSysShaderD3D.dll has the Direct3D versions of them.
// The virtual slots come from the tables of TSysShaderD3D.dll (0x1000a020, 0x1000a060 and 0x1000a0a0).
#ifndef TSYSSHADER_H
#define TSYSSHADER_H
#include "TShader.h"
#include "TCString.h"
#include "TIndexPoolResourceInterface.h"
#include "TVertexPoolResourceInterface.h"
#include "TVector.h"

namespace Toshi {

class TTextureResource;

class TSysMaterial : public TMaterial
{
public:
    TSysMaterial();
    virtual ~TSysMaterial();
    // the HAL shader sets the shader through the protected base setter
    friend class TSysShaderHAL;

    virtual bool Create();
    virtual bool Create(unsigned int flags);                            // slot 12
    virtual void SetBlendMode(int blendMode);                           // slot 13, name: guess

    void SetTexture(int stage, TTextureResource* texture) { m_apTextures[stage] = texture; }
    void SetColour(const TVector4& colour)
    {
        m_oColour = colour;
    }

protected:
    /* 0x40 */ TTextureResource* m_apTextures[4];     // name: caller (TSysMaterialHAL::PreRender)
    /* 0x50 */ int m_iBlendMode;                      // name: guess
    /* 0x54 */ TVector4 m_oColour;                    // name: caller (vertex shader constant 4; LoadTextures sets the ambient colour)
};

class TSysMesh : public TMesh
{
public:
    // How the vertices and the indices are used                        names: guess
    enum MESHFLAGS
    {
        FLAG_STATIC_VERTICES   = 0x01,
        FLAG_DYNAMIC_VERTICES  = 0x02,
        FLAG_VERTICES_4        = 0x04,
        FLAG_STATIC_INDICES    = 0x08,
        FLAG_DYNAMIC_INDICES   = 0x10,
        FLAG_INDICES_4         = 0x20,
        FLAG_TRIANGLE_LIST     = 0x40,
        FLAG_LOCKED            = 0x8000
    };

    // What Lock fills in
    struct LockBuffer
    {
        /* 0x00 */ TVertexPoolResourceInterface::LockBuffer m_oVertices;
        /* 0x28 */ TIndexPoolResourceInterface::LockBuffer m_oIndices;
    };

    TSysMesh();
    virtual ~TSysMesh();
    // the HAL shader sets the shader through the protected base setter
    friend class TSysShaderHAL;

    virtual bool Validate();
    virtual void Invalidate();
    // overloads get their slots in reverse order
    virtual bool Create(unsigned int flags, unsigned short maxVertices, unsigned short maxIndices);  // slot 12
    virtual bool Create(unsigned int unused, const char* fileName);                                 // slot 11
    virtual bool Lock(LockBuffer* buffer);                                                          // slot 13
    virtual void Unlock(unsigned short numVertices, unsigned short numIndices);                     // slot 14
    virtual TVertexPoolResourceInterface* GetVertexPool();                                          // slot 15
    virtual TIndexPoolResourceInterface* GetIndexPool();                                            // slot 16
    virtual void SetZBias(int zBias) = 0;                                                           // slot 17

    void SetMaterial(TSysMaterial* material) { TMesh::SetMaterial(material); }
    void SetUnk51(bool unk) { m_unk51 = unk; }
    unsigned int GetMaxVertices() const { return m_usMaxVertices; }     // name: guess (AParticleSystem::GetMesh)

protected:
    bool CreatePools();                                                 // name: guess
    void DestroyPools();                                                // name: guess
    bool LoadFromFile();                                                // name: guess

    /* 0x38 */ unsigned int m_uiMeshFlags;
    /* 0x3C */ unsigned short m_usMaxVertices;
    /* 0x3E */ unsigned short m_usMaxIndices;
    /* 0x40 */ TCString m_oFileName;                                    // name: guess
    /* 0x48 */ TVertexPoolResourceInterface* m_pVertexPool;
    /* 0x4C */ TIndexPoolResourceInterface* m_pIndexPool;
    /* 0x50 */ unsigned char m_unk50;
    /* 0x51 */ bool m_unk51;                                            // set for the decals with flag 2 (TTerrainDecalSection::BuildMeshes)
};

class TSysShader : public TShader
{
public:
    TSysShader();
    virtual ~TSysShader();

    virtual bool IsLightScattering();                                   // slot 12
    virtual void SetLightScattering(bool enable);                       // slot 13
    virtual TSysMaterial* CreateMaterial(const char* name) = 0;         // slot 14
    virtual TSysMesh* CreateMesh(const char* name) = 0;                 // slot 15
};

} // namespace Toshi

#endif
