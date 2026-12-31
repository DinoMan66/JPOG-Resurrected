// TTerrainDecalSection::Render: builds the meshes of the section when they are missing, and draws them.
#define TTERRAININTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TTerrainDecalSectionMesh.h"
#include "TLightingNode.h"
#include "TRenderContext.h"

namespace Toshi {

void TTerrainDecalSection::Render()
{
    TLightingNode* lightingNode = m_pDecal->m_pLightingNode;
    TRenderInterface* renderer = 0;
    TRenderContext* context = 0;
    TMatrix44 lightDirection;
    TMatrix44 lightColour;
    TVector4 ambientColour;
    if (lightingNode) {
        renderer = lightingNode->GetRenderer();
        context = lightingNode->GetRenderer()->GetCurrentRenderContext();
        lightDirection = renderer->GetLightDirectionMatrix();
        lightColour = renderer->GetLightColourMatrix();
        ambientColour = context->m_oAmbientColour;
        renderer->SetLightDirectionMatrix(lightingNode->GetLightDirectionMatrix());
        renderer->SetLightColourMatrix(lightingNode->GetLightColourMatrix());
        context->m_oAmbientColour = lightingNode->GetAmbientColour();
    }
    if (m_pSection) {
        signed char lod = m_pSection->GetLOD();
        if (m_iLOD != lod) {
            Invalidate();
            m_iLOD = lod;
        }
    }
    if (!m_unk0C) {
        switch (m_pDecal->GetType()) {
        case 0:
            Tesselate();
            break;
        case 0x10000000:
            NoTesselate();
            break;
        case 0x20000000: {
            // A rectangle along the axes: the corners tell which texture coordinates go where
            TVector2* points = m_pDecal->m_pPoints;
            float minX = points[0].x;
            float maxX = points[0].x;
            float minZ = points[0].y;
            float maxZ = points[0].y;
            int minXMinZ = 0;
            int maxXMinZ = 0;
            int minXMaxZ = 0;
            int maxXMaxZ = 0;
            for (int i = 1; i < 4; i++) {
                if (points[i].x < minX) {
                    minX = points[i].x;
                }
                if (points[i].x > maxX) {
                    maxX = points[i].x;
                }
                if (points[i].y < minZ) {
                    minZ = points[i].y;
                }
                if (points[i].y > maxZ) {
                    maxZ = points[i].y;
                }
                if (points[i].x == minX) {
                    if (points[i].y == minZ) {
                        minXMinZ = i;
                    }
                    if (points[i].y == maxZ) {
                        minXMaxZ = i;
                    }
                }
                if (points[i].x == maxX) {
                    if (points[i].y == maxZ) {
                        maxXMaxZ = i;
                    }
                    if (points[i].y == minZ) {
                        maxXMinZ = i;
                    }
                }
            }
            TVector2* uvs = m_pDecal->m_pUVs;
            BuildMeshesQuickClip(static_cast<int>(minX), static_cast<int>(minZ), static_cast<int>(maxX), static_cast<int>(maxZ),
                                 uvs[minXMinZ], uvs[maxXMinZ], uvs[minXMaxZ], uvs[maxXMaxZ]);
            break;
        }
        case 0x40000000: {
            TQList<TTerrainDecal::APoly>& polys = m_pDecal->m_oPolyList;
            while (!m_oMeshes.IsEmpty()) {
                delete m_oMeshes.RemoveHead();
            }
            if (polys.IsEmpty() == true) {
                return;                     // bug in the original: the lights of the decal stay on
            }
            int numPolys = m_pDecal->m_uiNumPolys;
            TTerrainDecalSectionMesh* mesh = new TTerrainDecalSectionMesh;
            mesh->f100058b0(numPolys, m_pDecal->m_iZBias, m_pDecal->m_pMaterial);
            TTerrainInterface* terrain = m_pDecal->m_pTerrain;
            for (TQList<TTerrainDecal::APoly>::Iterator it = polys.Begin(); it != polys.End(); ++it) {
                if (!mesh->f10005ac0()) {
                    mesh->f10005ae0();
                    m_oMeshes.InsertHead(mesh);
                    mesh = new TTerrainDecalSectionMesh;
                    mesh->f100058b0(numPolys, m_pDecal->m_iZBias, m_pDecal->m_pMaterial);
                }
                mesh->f10005940(it, terrain);
                numPolys--;
            }
            mesh->f10005ae0();
            m_oMeshes.InsertHead(mesh);
            m_unk0C = true;
            break;
        }
        }
    }
    for (signed char i = 0; i < m_iNumMeshes; i++) {
        m_apMeshes[i]->Render();
    }
    for (TQList<TTerrainDecalSectionMesh>::Iterator it = m_oMeshes.Begin(); it != m_oMeshes.End(); ++it) {
        it->Render();
    }
    if (lightingNode) {
        renderer->SetLightDirectionMatrix(lightDirection);
        renderer->SetLightColourMatrix(lightColour);
        context->m_oAmbientColour = ambientColour;
    }
}

} // namespace Toshi
