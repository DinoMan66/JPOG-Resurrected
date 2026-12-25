// AModelRepos: the loaded models and the instances of them.
#define TVECTOR_IMPLICIT_COPY
#include "AModelRepos.h"
#include "TTransformObject.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TGFXFileInstanceObject.h"
#include "TGFXFileObject.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"

extern AApplication g_oTheApp;

AModelRepos::AModelRepos()
    : m_unk14(2),
      m_unk18(1)
{
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    m_pSystemResource = renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(0x10));
}

AModelRepos::~AModelRepos()
{
    UnloadAllModels();
}

const AModel* AModelRepos::GetModel(const Toshi::TCString& name)
{
    for (Toshi::TNodeList<AModel>::Iterator it = m_oModels.Begin(); it != m_oModels.End(); ++it)
    {
        if (it->m_oName.CompareNoCase(name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}

bool AModelRepos::UnloadAllUnusedModels()
{
    Toshi::TNodeList<AModel>::Iterator it = m_oModels.Begin();
    while (it != m_oModels.End())
    {
        AModel* model = it.Get();
        ++it;
        if (model->m_iNumUsers == 0)
        {
            UnloadModel(model->m_uiUID);
        }
    }
    return true;
}

bool AModelRepos::SetRootNodeOffset(AModel* model, const Toshi::TVector3& offset)
{
    if (model)
    {
        model->m_pRootNodeOffset = new Toshi::TVector3(offset);
        return true;
    }
    return false;
}

bool AModelRepos::SetRootNodeRotOffset(AModel* model, const Toshi::TVector3& offset)
{
    if (model)
    {
        model->m_oRootNodeRotOffset = offset;
        return true;
    }
    return false;
}

bool AModelRepos::IsRootNodeSetup(AModel* model)
{
    if (model)
    {
        return model->m_pRootNodeOffset ? true : false;
    }
    return false;
}

AInstanceNode* AModelRepos::RemoveInvisibleModel(AInstanceNode* node)
{
    AModel* model = node->m_pOwnerModel;
    if (node->m_pModel->m_pOwnerList != &model->m_oVisibleInstances)
    {
        return node;
    }
    model->m_oVisibleInstances.Remove(node->m_pModel);
    node->m_pModel->m_pInstance->SetVisible(false);
    if (model->m_pMainInstance)
    {
        model->m_oFreeInstances.InsertTail(node->m_pModel);
        node->m_pModel->m_pOwnerList = &model->m_oFreeInstances;
        node->m_pModel = model->m_pMainInstance;
    }
    else
    {
        model->m_pMainInstance = node->m_pModel;
        node->m_pModel->m_pOwnerList = 0;
    }
    return node;
}

void AModelRepos::SetMainInstanceVisibilty()
{
    for (Toshi::TNodeList<AModel>::Iterator it = m_oModels.Begin(); it != m_oModels.End(); ++it)
    {
        if (it->m_pMainInstance)
        {
            it->m_pMainInstance->m_pInstance->SetVisible(false);
        }
    }
}

int AModelRepos::GetNumMainInstances()
{
    int total = 0;
    for (Toshi::TNodeList<AModel>::Iterator it = m_oModels.Begin(); it != m_oModels.End(); ++it)
    {
        if (it->m_pMainInstance)
        {
            total++;
        }
    }
    return total;
}

void AModelRepos::DestroyModelInstanceDirect(Toshi::TGFXFileInstanceObject* instance)
{
    instance->DestroyResource();
}

Toshi::TGFXFileInstanceObject* AModelRepos::CreateNewModelInstanceDirect(unsigned int uid, Toshi::TResource* parent)
{
    const AModel* model = GetModel(uid);
    if (!model)
    {
        return 0;
    }
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    if (!parent)
    {
        parent = renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(0x11));
    }
    return model->m_pGFXFile->CreateInstance(GetUniqueName(const_cast<AModel*>(model)).GetString(0), parent);
}

AInstanceNode* AModelRepos::InstantiateVisibleModel(AInstanceNode* node)
{
    AModel* model = node->m_pOwnerModel;
    if (node->m_pModel->m_pOwnerList == &model->m_oVisibleInstances)
    {
        return node;
    }
    if (node->m_pModel->m_pOwnerList == 0 && model->m_iNumUsers - model->m_oVisibleInstances.Count() == 1)
    {
        // the last user takes the main instance
        model->m_pMainInstance = 0;
    }
    else if (model->m_oFreeInstances.Count() > 0)
    {
        node->m_pModel = model->m_oFreeInstances.RemoveHead();
    }
    else
    {
        node->m_pModel = new AInstanceNodeModel;
        node->m_pModel->m_pInstance = model->m_pGFXFile->CreateInstance(GetUniqueName(model).GetString(0), node->m_pParentResource);
    }
    node->m_pModel->m_pOwnerList = &model->m_oVisibleInstances;
    node->m_pModel->m_pInstance->GetTransformObject()->SetParent(node->m_pParentResource);
    model->m_oVisibleInstances.InsertTail(node->m_pModel);
    return node;
}

AInstanceNode* AModelRepos::InstantiateModel(AModel* model, Toshi::TResource* resource)
{
    if (model == 0)
    {
        return 0;
    }
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    model->m_iNumUsers++;
    if (resource == 0)
    {
        resource = renderer->GetSystemResource(static_cast<Toshi::TRenderInterface::SYSRESOURCES>(0x11));
    }
    AInstanceNode* node = new AInstanceNode;
    node->m_pParentResource = resource;
    node->m_pOwnerModel = model;
    if (model->m_pMainInstance)
    {
        node->m_pModel = model->m_pMainInstance;
        return node;
    }
    if (model->m_oFreeInstances.Count() > 0)
    {
        node->m_pModel = model->m_oFreeInstances.RemoveHead();
        node->m_pModel->m_pOwnerList = 0;
        model->m_pMainInstance = node->m_pModel;
        return node;
    }
    model->m_pMainInstance = new AInstanceNodeModel;
    model->m_pMainInstance->m_pInstance = model->m_pGFXFile->CreateInstance(GetUniqueName(model).GetString(0), resource);
    model->m_pMainInstance->m_pOwnerList = 0;
    node->m_pModel = model->m_pMainInstance;
    return node;
}
