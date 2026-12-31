// TTerrainDecalMesh: makes the sixteen meshes that all terrain decals share.
#define TTERRAININTERFACE_EXPORTS
#include "TTerrainInterface.h"
#include "TSysShader.h"
#include "TRenderContext.h"
#include "TNewDelete.h"

namespace Toshi {

struct DecalMeshVertex
{
    TVector3 m_oPosition;
    unsigned int m_uiColour;
    TVector2 m_oTexCoord;
};

extern int g_10012160;                  // how many corners the picture is turned (1)

// Each mesh is a square of 8 x 8, made of four triangles that meet in the middle. The number of the mesh has a bit for each
// side; on the marked sides the picture is turned the other way.
void __stdcall TTerrainDecalMesh::Create()
{
    if (sm_bCreated) {
        return;
    }
    sm_bCreated = true;
    sm_apMeshes = new TSysMesh*[16];

    TVector2 corners[4];
    corners[2] = TVector2::VEC_ZERO;
    corners[1] = TVector2::VEC_ZERO;
    corners[3] = TVector2::VEC_ZERO;
    corners[0] = TVector2::VEC_ZERO;
    TVector2 centre = TVector2::VEC_ZERO;
    corners[1].x += 8.0f;
    corners[0].x += 8.0f;
    corners[2].y += 8.0f;
    corners[1].y += 8.0f;
    centre.x += 4.0f;
    centre.y += 4.0f;

    TVector2 texCoords[4];
    texCoords[2].Set(0.0f, 1.0f);
    texCoords[1].Set(1.0f, 1.0f);
    texCoords[3].Set(0.0f, 0.0f);
    texCoords[0].Set(1.0f, 0.0f);
    TVector2 centreTexCoord(0.5f, 0.5f);

    TSysShader* shader = static_cast<TSysShader*>(
        TRenderInterface::GetRenderer()->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(8)));
    for (unsigned int mesh = 0; mesh < 16; mesh++) {
        sm_apMeshes[mesh] = shader->CreateMesh(0);
        if (sm_apMeshes[mesh] != 0
            && sm_apMeshes[mesh]->Create(TSysMesh::FLAG_STATIC_VERTICES | TSysMesh::FLAG_STATIC_INDICES, 12, 12) == true) {
            TSysMesh::LockBuffer buffer;
            sm_apMeshes[mesh]->Lock(&buffer);
            DecalMeshVertex* vertices = reinterpret_cast<DecalMeshVertex*>(buffer.m_oVertices.m_apStreams[0]);
            unsigned short* indices = buffer.m_oIndices.m_pIndices;
            int numVertices = 0;
            for (int side = 0; side < 4; side++) {
                int sideBit = 1 << side;
                int turn;
                if (mesh & sideBit) {
                    if (sideBit == 2 || sideBit == 8) {
                        turn = g_10012160;
                    } else {
                        turn = 0;
                    }
                } else {
                    if (sideBit == 2 || sideBit == 8) {
                        turn = 0;
                    } else {
                        turn = g_10012160;
                    }
                }
                const TVector2& next = corners[(side + 1) & 3];
                vertices[numVertices].m_oPosition.Set(next.x, -1.775f, next.y);
                vertices[numVertices + 1].m_oPosition.Set(centre.x, -1.775f, centre.y);
                const TVector2& corner = corners[side & 3];
                vertices[numVertices + 2].m_oPosition.Set(corner.x, -1.775f, corner.y);
                vertices[numVertices].m_oTexCoord = texCoords[(side + turn + 1) & 3];
                vertices[numVertices + 1].m_oTexCoord = centreTexCoord;
                vertices[numVertices + 2].m_oTexCoord = texCoords[(side + turn) & 3];
                vertices[numVertices].m_uiColour = 0xFFFFFFFF;
                vertices[numVertices + 1].m_uiColour = 0xFFFFFFFF;
                vertices[numVertices + 2].m_uiColour = 0xFFFFFFFF;
                indices[numVertices] = numVertices;
                indices[numVertices + 1] = numVertices + 1;
                indices[numVertices + 2] = numVertices + 2;
                numVertices += 3;
            }
            sm_apMeshes[mesh]->Unlock(numVertices, numVertices);
            sm_apMeshes[mesh]->SetZBias(2);
        }
    }
}

// Draws the squares for the marked quarters of the section. The exit mask holds four bits for each quarter, the sides on which
// the picture is turned; the upper four bits of the block mask choose the other material.
void TTerrainDecalMesh::Render(TTerrainSection* pSection)
{
    if (!m_ucBlockMask) {
        return;
    }
    TVector3 offset = TVector3::VEC_ZERO;
    TRenderContext* context = TRenderInterface::GetRenderer()->GetCurrentRenderContext();
    TMatrix44 matrix = context->GetModelViewMatrix();
    TVector3 translation = matrix.GetTranslation3();
    unsigned int sectionX;
    unsigned int sectionZ;
    pSection->GetPos(sectionX, sectionZ);
    float x = sectionX * 16;
    float z = sectionZ * 16;
    for (int block = 0; block < 4; block++) {
        if (m_ucBlockMask & (1 << block)) {
            unsigned int exits = ((m_uiExitMask & (0xF << (block * 4))) >> (block * 4)) & 0xF;
            if (m_ucBlockMask & (1 << (block + 4))) {
                sm_apMeshes[exits]->SetMaterial(static_cast<TSysMaterial*>(sm_pAltMaterial));
            } else {
                sm_apMeshes[exits]->SetMaterial(static_cast<TSysMaterial*>(sm_pNormMaterial));
            }
            offset.z = block >= 2 ? z + 8.0f : z;
            offset.x = (block & 1) ? x + 8.0f : x;
            matrix.Translate(offset);
            context->SetModelViewMatrix(matrix);
            sm_apMeshes[exits]->Render();
            matrix.m_f41 = translation.x;
            matrix.m_f42 = translation.y;
            matrix.m_f43 = translation.z;
        }
    }
    context->SetModelViewMatrix(matrix);
}

} // namespace Toshi
