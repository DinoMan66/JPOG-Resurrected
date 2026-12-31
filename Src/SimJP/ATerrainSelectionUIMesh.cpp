// ATerrainSelection::UIMesh: creation of the mesh, which the selection calls out of line.
#include "ATerrainSelection.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TRenderInterface.h"
#include "TSysShader.h"

extern AApplication g_oTheApp;

ATerrainSelection::UIMesh::~UIMesh()
{
    if (m_pMesh)
    {
        m_pMesh->DestroyResource();
    }
}

bool ATerrainSelection::UIMesh::f5260f0(Toshi::TSysMaterial* material)
{
    Toshi::TSysShader* shader = static_cast<Toshi::TSysShader*>(g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(8)));
    m_pMesh = shader->CreateMesh(0);
    if (m_pMesh && m_pMesh->Create(0x64, 289, 578) == true)
    {
        m_pMesh->SetMaterial(material);
        return true;
    }
    if (m_pMesh)
    {
        m_pMesh->DestroyResource();
        m_pMesh = 0;
    }
    return false;
}
