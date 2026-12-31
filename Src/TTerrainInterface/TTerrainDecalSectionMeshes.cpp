// TTerrainDecalSection::BuildMeshes: makes meshes from the triangles that the clipping has left in the buffers.
#define TTERRAININTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTerrainInterface.h"
#include "TMath.h"
#include "TTerrainDecalSectionMesh.h"

namespace Toshi {

// The most triangles that one mesh takes: 1023 vertices
static const int MAX_TRIANGLES = 341;

// name: guess
static inline unsigned int PackColour(float alpha, const TVector3& colour)
{
    return (static_cast<unsigned int>(alpha * 255.0f) << 24) | (static_cast<unsigned int>(colour.x * 255.0f) << 16)
        | (static_cast<unsigned int>(colour.y * 255.0f) << 8) | static_cast<unsigned int>(colour.z * 255.0f);
}

void TTerrainDecalSection::BuildMeshes(int numVertices)
{
    TTerrainInterface* terrain = m_pDecal->m_pTerrain;
    unsigned int colour = 0xFFFFFFFF;
    int vertex = 0;
    TSysShader* shader = static_cast<TSysShader*>(
        TRenderInterface::GetRenderer()->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(8)));
    if (numVertices > 0) {
        unsigned short numTriangles = numVertices / 3;
        m_iNumMeshes = (numTriangles + MAX_TRIANGLES - 1) / MAX_TRIANGLES;
        m_apMeshes = new TSysMesh*[m_iNumMeshes];
        TVector3 decalColour = m_pDecal->m_oColour;
        bool coloured = (m_pDecal->m_uiFlags & 1) == 1;
        if (coloured) {
            decalColour.x = TMath::Min(decalColour.x, 1.0f);
            decalColour.y = TMath::Min(decalColour.y, 1.0f);
            decalColour.z = TMath::Min(decalColour.z, 1.0f);
            colour = PackColour(m_pDecal->m_fAlpha, decalColour);
        }
        for (unsigned short i = 0; i < m_iNumMeshes; i++) {
            TSysMesh::LockBuffer buffer;
            int numMeshTriangles;
            if (numTriangles > MAX_TRIANGLES) {
                numMeshTriangles = MAX_TRIANGLES;
                numTriangles -= MAX_TRIANGLES;
            } else {
                numMeshTriangles = numTriangles;
                numTriangles = 0;
            }
            unsigned short numMeshVertices = numMeshTriangles * 3;
            m_apMeshes[i] = shader->CreateMesh(0);
            m_apMeshes[i]->Create(TSysMesh::FLAG_STATIC_VERTICES | TSysMesh::FLAG_STATIC_INDICES, numMeshVertices, numMeshVertices);
            m_apMeshes[i]->Lock(&buffer);
            unsigned short* indices = buffer.m_oIndices.m_pIndices;
            DecalVertex* vertices = reinterpret_cast<DecalVertex*>(buffer.m_oVertices.m_apStreams[0]);
            m_apMeshes[i]->SetUnk51((m_pDecal->m_uiFlags & 2) == 2);
            for (int j = 0; j < numMeshVertices; j++) {
                int x = TMath::FloorToInt(s_avGeomBuffer[vertex].x);
                int z = TMath::FloorToInt(s_avGeomBuffer[vertex].y);
                float height = terrain->GetLODHeight(static_cast<float>(x), static_cast<float>(z));
                if (!coloured) {
                    decalColour.Set(1.0f, 1.0f, 1.0f);
                    colour = PackColour(m_pDecal->m_fAlpha, decalColour);
                }
                vertices->m_oPosition.x = s_avGeomBuffer[vertex].x;
                vertices->m_oPosition.y = -height;
                vertices->m_oPosition.z = s_avGeomBuffer[vertex].y;
                vertices->m_uiColour = colour;
                vertices->m_oTexCoord = s_avUVBuffer[vertex];
                vertices++;
                vertex++;
            }
            for (int index = 0; index < numMeshVertices; index += 3) {
                indices[0] = index;
                indices[1] = index + 1;
                indices[2] = index + 2;
                indices += 3;
            }
            m_apMeshes[i]->Unlock(numMeshVertices, numMeshVertices);
            m_apMeshes[i]->SetMaterial(static_cast<TSysMaterial*>(m_pDecal->m_pMaterial));
            m_apMeshes[i]->SetZBias(m_pDecal->m_iZBias);
        }
    }
    m_unk0C = true;
}

// Lays the decal over the terrain as strips with one vertex for each sample of the height field. The texture coordinates are
// those of the four corners.
void TTerrainDecalSection::BuildMeshesQuickClip(int startX, int startZ, int endX, int endZ, const TVector2& uvStart, const TVector2& uvEndX,
                                                const TVector2& uvEndZ, const TVector2& uvEnd)
{
    TTerrainInterface* terrain = m_pDecal->m_pTerrain;
    if (startX >= terrain->GetSizeX() || startZ >= terrain->GetSizeZ() || endX <= 0 || endZ <= 0) {
        return;
    }
    int width = endX - startX;
    if (width <= 0) {
        return;
    }
    int depth = endZ - startZ;
    if (depth <= 0) {
        return;
    }
    unsigned int colour = 0xFFFFFFFF;
    TSysShader* shader = static_cast<TSysShader*>(
        TRenderInterface::GetRenderer()->GetSystemResource(static_cast<TRenderInterface::SYSRESOURCES>(8)));
    int pointsX = width + 1;
    int pointsZ = depth + 1;
    if (pointsX * pointsZ > 0) {
        m_iNumMeshes = 1;
        m_apMeshes = new TSysMesh*[1];
        TVector3 decalColour = m_pDecal->m_oColour;
        bool coloured = (m_pDecal->m_uiFlags & 1) == 1;
        if (coloured) {
            decalColour.x = TMath::Min(decalColour.x, 1.0f);
            decalColour.y = TMath::Min(decalColour.y, 1.0f);
            decalColour.z = TMath::Min(decalColour.z, 1.0f);
            colour = PackColour(m_pDecal->m_fAlpha, decalColour);
        }
        float stepX = 1.0f / width;
        float stepZ = 1.0f / depth;
        TSysMesh::LockBuffer buffer;
        if (startX + width + 1 > endX + 1) {
            pointsX = endX - startX + 1;
        }
        if (startZ + depth + 1 > endZ + 1) {
            pointsZ = endZ - startZ + 1;
        }
        int numVertices = pointsX * pointsZ;
        int numIndices = (numVertices - pointsX + pointsZ - 1) * 2;
        m_apMeshes[0] = shader->CreateMesh(0);
        m_apMeshes[0]->Create(TSysMesh::FLAG_STATIC_VERTICES | TSysMesh::FLAG_STATIC_INDICES | 0x40, numVertices, numIndices);
        m_apMeshes[0]->Lock(&buffer);
        unsigned short* indices = buffer.m_oIndices.m_pIndices;
        DecalVertex* vertices = reinterpret_cast<DecalVertex*>(buffer.m_oVertices.m_apStreams[0]);
        m_apMeshes[0]->SetUnk51((m_pDecal->m_uiFlags & 2) == 2);
        for (int z = startZ; z < startZ + pointsZ; z++) {
            float fractionZ = (z - startZ) * stepZ;
            TVector2 uvLeft;
            TVector2 uvRight;
            uvLeft.Lerp(uvStart, uvEndZ, fractionZ);
            uvRight.Lerp(uvEndX, uvEnd, fractionZ);
            for (int x = startX; x < startX + pointsX; x++) {
                TVector2 uv;
                uv.Lerp(uvLeft, uvRight, (x - startX) * stepX);
                float height = terrain->GetLODHeight(static_cast<float>(x), static_cast<float>(z));
                if (!coloured) {
                    decalColour.Set(1.0f, 1.0f, 1.0f);
                    colour = PackColour(m_pDecal->m_fAlpha, decalColour);
                }
                vertices->m_oPosition.x = x;
                vertices->m_oPosition.y = -0.1f - height;
                vertices->m_oPosition.z = z;
                vertices->m_uiColour = colour;
                vertices->m_oTexCoord = uv;
                vertices++;
            }
        }
        // One strip: the first and the last index of a row twice, to get to the next row
        for (int row = 0; row < pointsZ - 1; row++) {
            int index = row * pointsX;
            *indices++ = index;
            for (int column = 0; column < pointsX; column++) {
                *indices++ = index;
                *indices++ = index + pointsX;
                index++;
            }
            *indices++ = index + pointsX - 1;
        }
        m_apMeshes[0]->Unlock(numVertices, numIndices);
        m_apMeshes[0]->SetMaterial(static_cast<TSysMaterial*>(m_pDecal->m_pMaterial));
        m_apMeshes[0]->SetZBias(m_pDecal->m_iZBias);
    }
    m_unk0C = true;
}

} // namespace Toshi
