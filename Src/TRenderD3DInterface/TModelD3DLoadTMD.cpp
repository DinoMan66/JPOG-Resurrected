// Toshi::TModelD3D::LoadTMDHAL - the skinned meshes of each level of detail, read from a TMD file after TModel::LoadTMD
// has read the rest.
// The file's records and the skin mesh are described here only as far as the loader uses them; the field names
// follow that use (names: guess).
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TModelD3D.h"
#include "TFile.h"
#include "TMaterialLibrary.h"
#include "TRenderInterface.h"
#include "TSkinShaderD3D.h"
#include "TVertexPoolResourceInterface.h"
#include "TIndexPoolResourceInterface.h"
#include "TIndexFactoryResourceInterface.h"

namespace Toshi {

namespace {

// The record before the levels of detail
struct TMDHeader
{
    /* 0x00 */ int m_iLODCount;
    /* 0x04 */ float m_fCoarseBoundingRadius;
};

// The record of one level of detail: its meshes (two counts, added together) and its visibility sphere
struct TMDLODHeader
{
    /* 0x00 */ int m_iNumMeshes;
    /* 0x04 */ int m_iNumExtraMeshes;
    /* 0x08 */ TSphere m_oVisSphere;
};

// The record of one mesh
struct TMDMeshHeader
{
    /* 0x00 */ unsigned int m_uiNumSubMeshes;
    /* 0x04 */ unsigned int m_uiMaxIndices;
    /* 0x08 */ unsigned int m_uiMaxVertices;
    /* 0x0C */ char m_szMaterialName[0x20];
};

// The record of one sub-mesh; its bone indices, its vertices and its indices follow it in the file
struct TMDSubMeshHeader
{
    /* 0x00 */ unsigned int m_uiNumIndices;
    /* 0x04 */ unsigned int m_uiNumVertices;
    /* 0x08 */ unsigned int m_uiNumBones;
    /* 0x0C */ unsigned int m_uiUnk0C;
    /* 0x10 */ unsigned int m_auiUnk10[6];
};

// A sub-mesh of a skin mesh (0x98)
struct TSkinSubMesh
{
    /* 0x00 */ TMesh* m_pMesh;
    /* 0x04 */ unsigned short m_usUnk04;
    /* 0x06 */ unsigned short m_usUnk06;
    /* 0x08 */ TIndexPoolResourceInterface* m_pIndexPool;
    /* 0x0C */ unsigned int m_auiUnk0C[6];
    /* 0x24 */ unsigned int m_uiNumBones;
    /* 0x28 */ unsigned int m_auiBones[28];
};

// The skin mesh's slots after TMesh's, and its sub-meshes (the skin shader's TSkinMesh)
class TSkinMeshTMD : public TMesh
{
public:
    virtual bool Create(unsigned int flags, unsigned short maxVertices, unsigned int numSubMeshes) = 0;   // slot 11
    virtual bool Lock(TVertexPoolResourceInterface::LockBuffer* buffer) = 0;                            // slot 12
    virtual void Unlock(unsigned short numVertices) = 0;                                                 // slot 13

    void SetMaterial(TMaterial* material) { TMesh::SetMaterial(material); }
    TSkinSubMesh* GetSubMesh(unsigned int index) { return &m_pSubMeshes[index]; }

private:
    /* 0x38 */ unsigned int m_aUnk38[3];
    /* 0x44 */ TSkinSubMesh* m_pSubMeshes;
};

const TClass* s_pSkinMaterialClass;

} // namespace

bool TModelD3D::LoadTMDHAL(TFile* file)
{
    TRenderInterface* renderer = TRenderInterface::GetRenderer();
    TMDHeader header;
    file->Read(&header, sizeof(header));
    m_iLODCount = header.m_iLODCount;
    m_fCoarseBoundingRadius = header.m_fCoarseBoundingRadius;
    for (int lod = 0; lod < m_iLODCount; lod++)
    {
        TMDLODHeader lodHeader;
        file->Read(&lodHeader, sizeof(lodHeader));
        m_aLODs[lod].m_iMeshCount = lodHeader.m_iNumMeshes + lodHeader.m_iNumExtraMeshes;
        m_aLODs[lod].m_ppMeshes = static_cast<TMesh**>(tmalloc((lodHeader.m_iNumMeshes + lodHeader.m_iNumExtraMeshes) * sizeof(TMesh*), 0, -1));
        m_aLODs[lod].m_oVisSphere = lodHeader.m_oVisSphere;
        TVertexPoolResourceInterface::LockBuffer vertexLock;
        TSkinShader* shader = static_cast<TSkinShader*>(renderer->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(9)));
        int meshIndex = 0;
        for (unsigned int i = 0; i < (unsigned int)lodHeader.m_iNumMeshes; i++)
        {
            TMDMeshHeader meshHeader;
            file->Read(&meshHeader, sizeof(meshHeader));
            TSkinMeshTMD* mesh = reinterpret_cast<TSkinMeshTMD*>(shader->CreateMesh(0));
            mesh->Create(0, static_cast<unsigned short>(meshHeader.m_uiMaxVertices), meshHeader.m_uiNumSubMeshes);

            // The material by its name; a skin material of the shader's own when the library has none
            if (s_pSkinMaterialClass == 0)
            {
                s_pSkinMaterialClass = TClass::Find("TSkinMaterial", 0);
            }
            TMaterial* material = renderer->GetMaterialLibraryManager()->GetMaterial(meshHeader.m_szMaterialName);
            if (material == 0 || material->IsA(*s_pSkinMaterialClass) != true)
            {
                TSkinMaterial* skinMaterial = shader->CreateMaterial(0);
                skinMaterial->vf12(0);
                skinMaterial->SetFlag(1, false);
                skinMaterial->SetFirstTexture(renderer->m_pInvalidTexture);
                material = skinMaterial;
            }
            mesh->SetMaterial(material);
            m_aLODs[lod].m_ppMeshes[meshIndex++] = mesh;

            for (unsigned int s = 0; s < meshHeader.m_uiNumSubMeshes; s++)
            {
                TSkinSubMesh* subMesh = mesh->GetSubMesh(s);
                TMDSubMeshHeader subHeader;
                file->Read(&subHeader, sizeof(subHeader));
                file->Read(subMesh->m_auiBones, subHeader.m_uiNumBones * sizeof(unsigned int));
                subMesh->m_pMesh = mesh;
                if (subMesh->m_pIndexPool == 0)
                {
                    TIndexFactoryResourceInterface* indexFactory = static_cast<TIndexFactoryResourceInterface*>(
                        mesh->GetRenderer()->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(6)));
                    subMesh->m_pIndexPool = indexFactory->CreatePool(static_cast<unsigned short>(meshHeader.m_uiMaxIndices), 9);
                }
                subMesh->m_uiNumBones = subHeader.m_uiNumBones;
                subMesh->m_usUnk06 = static_cast<unsigned short>(subHeader.m_uiUnk0C);
                subMesh->m_auiUnk0C[0] = subHeader.m_auiUnk10[0];
                subMesh->m_auiUnk0C[1] = subHeader.m_auiUnk10[1];
                subMesh->m_auiUnk0C[2] = subHeader.m_auiUnk10[2];
                subMesh->m_auiUnk0C[3] = subHeader.m_auiUnk10[3];
                subMesh->m_auiUnk0C[4] = subHeader.m_auiUnk10[4];
                subMesh->m_auiUnk0C[5] = subHeader.m_auiUnk10[5];
                // The vertices (0x28 bytes each) into the mesh's pool, the indices into the sub-mesh's own
                if (subHeader.m_uiNumVertices != 0 && mesh->Lock(&vertexLock) == true)
                {
                    file->Read(vertexLock.m_apStreams[0], subHeader.m_uiNumVertices * 0x28);
                    mesh->Unlock(static_cast<unsigned short>(subHeader.m_uiNumVertices));
                }
                if (subHeader.m_uiNumIndices != 0)
                {
                    TIndexPoolResourceInterface::LockBuffer indexLock;
                    subMesh->m_pIndexPool->Lock(&indexLock);
                    file->Read(indexLock.m_pIndices, subHeader.m_uiNumIndices * sizeof(unsigned short));
                    subMesh->m_pIndexPool->Unlock(static_cast<unsigned short>(subHeader.m_uiNumIndices));
                }
            }
        }
    }
    return true;
}

} // namespace Toshi
