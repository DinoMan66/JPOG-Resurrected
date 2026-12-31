// Toshi::TTerrainMesh - a piece of the terrain, without what depends on Direct3D. TTerrainShaderD3D.dll holds its code (not
// exported) and derives TTerrainMeshHAL from it; TTerrainInterface.dll draws it through the virtual functions.
#ifndef TTERRAINMESH_H
#define TTERRAINMESH_H
#include "TIndexPoolResourceInterface.h"
#include "TShader.h"
#include "TVector.h"
#include "TVertexPoolResourceInterface.h"

namespace Toshi {

class TTerrainDecal;
class TTerrainShaderHAL;
class TVertexFactoryResourceInterface;

class TTerrainMesh : public TMesh
{
    TOSHI_DECLARE_CLASS(TTerrainMesh)
public:
    // What Lock fills in
    struct LockBuffer
    {
        /* 0x00 */ TVertexPoolResourceInterface::LockBuffer m_oVertices;
        /* 0x28 */ TIndexPoolResourceInterface::LockBuffer m_oIndices;
    };

    TTerrainMesh();
    virtual ~TTerrainMesh();
    // virtual functions in the original vtable order (slot 10 is Render)
    virtual void vf11();
    virtual bool Create(unsigned int flags, unsigned int numVertices, unsigned int numIndices);  // slot 12 names: guess (TTerrainInterface::Create)
    virtual bool Lock(LockBuffer* buffer);                              // slot 13 names: caller (ASimJPTerrain::Precache), as in TSysMesh
    virtual void Unlock(unsigned short numVertices, unsigned short numIndices); // slot 14
    virtual bool RenderDecal(TTerrainDecal* decal) = 0;                 // slot 15
    virtual TVertexPoolResourceInterface* GetVertexPool();              // slot 16 names of the two: as in TSysMesh (TTerrainShaderHAL::Render)
    virtual TIndexPoolResourceInterface* GetIndexPool();                // slot 17
    virtual void vf18(unsigned short packedLOD);                        // slot 18 parameter: caller (TTerrainInterface::ActivateTerrainSection)
    virtual void vf19();
    virtual void vf20();
    // The level of detail of the mesh and of the four next to it; uniform is true when all are the same.
    // names: guess (TTerrainShaderHAL::Render)
    virtual void GetLODs(unsigned char* lod, unsigned char* neighbour0, unsigned char* neighbour1, unsigned char* neighbour2,
                         unsigned char* neighbour3, bool* uniform);     // slot 21
    virtual void vf22(bool underWater);                                 // slot 22 parameter: guess (ActivateTerrainSection: lowest height <= 0)
    virtual bool Allocate() = 0;                                        // slot 23
    virtual void Deallocate() = 0;                                      // slot 24
    const TVector3& GetPosition() const { return m_oPosition; }                 // name: guess
    void SetPosition(const TVector3& position) { m_oPosition = position; }      // name: guess
    friend class TTerrainShaderHAL;     // CreateMesh sets the shader
    friend class TTerrainInterface;     // Create sets the material

protected:
    /* 0x38 */ TVector3 m_oPosition;                                    // name: caller (ASimJPTerrain::Precache)
    /* 0x44 */ unsigned int m_unk44;
    /* 0x48 */ unsigned short m_unk48;
    /* 0x4C */ unsigned int m_unk4C;
    /* 0x50 */ unsigned short m_unk50;
    /* 0x54 */ TVertexFactoryResourceInterface* m_pVertexFactory;    // name: caller (TTerrainMeshHAL::Allocate)
    /* 0x58 */ TResource* m_unk58;                 // two parts of the vertex and index pools
    /* 0x5C */ TResource* m_unk5C;
};

} // namespace Toshi
#endif
