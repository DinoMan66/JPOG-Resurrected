// A mesh that a terrain decal section owns, made from the triangles of the decal.
// class name: guess (0x5B00 destroys the resource, TTerrainDecalSection::Invalidate deletes the list)
#ifndef TTERRAINDECALSECTIONMESH_H
#define TTERRAINDECALSECTIONMESH_H
#include "TSysShader.h"
#include "TTerrainInterface.h"

namespace Toshi {

// A vertex of a decal
struct DecalVertex
{
    TVector3 m_oPosition;
    unsigned int m_uiColour;
    TVector2 m_oTexCoord;
};

class TTerrainDecalSectionMesh : public TQList<TTerrainDecalSectionMesh>::TNode
{
public:
    TTerrainDecalSectionMesh() : m_pMesh(0), m_iNumVertices(0), m_iNumIndices(0), m_pIndices(0), m_pVertices(0) {}
    ~TTerrainDecalSectionMesh();

    void f100058b0(int numTriangles, int zBias, TMaterial* material);           // makes the mesh and locks it
    void f10005940(TTerrainDecal::APoly* poly, TTerrainInterface* terrain);     // adds a triangle
    bool f10005ac0();                                                           // whether there is room for another triangle
    void f10005ae0();                                                           // unlocks the mesh
    void Render() { m_pMesh->Render(); }

private:
    /* 0x08 */ TSysMesh* m_pMesh;
    /* 0x0C */ int m_iNumVertices;                      // names: function (f10005940)
    /* 0x10 */ int m_iNumIndices;
    /* 0x14 */ TSysMesh::LockBuffer m_oBuffer;
    /* 0x44 */ unsigned short* m_pIndices;
    /* 0x48 */ DecalVertex* m_pVertices;
};

} // namespace Toshi
#endif
