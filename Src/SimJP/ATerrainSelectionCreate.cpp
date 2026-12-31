// ATerrainSelection: creation of the meshes and the material that draw the selection.
#define TQLIST_FORM 4
#include "ATerrainSelection.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"
#include "TSysShader.h"

extern AApplication g_oTheApp;

ATerrainSelection::ATerrainSelection()
    : m_oCenter(8.0f, 8.0f),
      m_oColour(1.0f, 1.0f, 1.0f),
      m_uiWidth(8),
      m_uiHeight(8),
      m_fUnk40(1.0f),
      m_ucFlags(0),
      m_eSelectionType(static_cast<eTerrainSelectTypeEnum>(7)),
      m_pDecal(0),
      m_bRenderMesh(false),
      m_uiNumTerraformObstructions(0)
{
    m_pMaterial = 0;
    m_eMeshTerrainType = 2;
}

ATerrainSelection::~ATerrainSelection()
{
    if (m_pMaterial)
    {
        m_pMaterial->DestroyResource();
    }
    UIFootPrint* footPrint = m_oFootPrints.RemoveHead();
    while (footPrint)
    {
        delete footPrint;
        footPrint = m_oFootPrints.RemoveHead();
    }
    footPrint = m_oFreeFootPrints.RemoveHead();
    while (footPrint)
    {
        delete footPrint;
        footPrint = m_oFreeFootPrints.RemoveHead();
    }
}

bool ATerrainSelection::OnCreate()
{
    CreateTexture();
    for (int i = 0; i < 128; i++)
    {
        UIMesh* mesh = new UIMesh;
        mesh->f5260f0(m_pMaterial);
        m_oFreeUIMeshes.InsertHead(mesh);
        m_oFreeFootPrints.InsertHead(new UIFootPrint);
    }
    return Toshi::TTask::OnCreate();
}

void ATerrainSelection::CreateTexture()
{
    Toshi::TSysShader* shader = static_cast<Toshi::TSysShader*>(g_oTheApp.GetRootTask()->GetRenderInterface()->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(8)));
    m_pMaterial = shader->CreateMaterial(0);
    m_pMaterial->Create(0);
    Toshi::TTextureResource* texture = g_oTheApp.GetRootTask()->GetGameController()->GetTexture(2);
    m_pMaterial->SetNumTextures(1);
    m_pMaterial->SetTexture(0, texture);
    m_pMaterial->Validate();
    m_pMaterial->SetBlendMode(3);
    m_pMaterial->SetFlag(1, true);
}

void ATerrainSelection::Render()
{
    m_oFreeUIMeshes.Append(m_oUIMeshes);
    if (IsActive() == true && m_bRenderMesh == true)
    {
        RenderMesh();
    }
    RenderUIMeshes();
}
