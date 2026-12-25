// AVisibleUnit: components, sounds and the scene graph.
#define TOSHI_MATRIX_SET_INLINED
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AAccessorCollection.h"
#include "AInstanceNode.h"
#include "AUnitComponent.h"
#include "AUnitFactoryUnitType.h"
#include "ARegisteredClasses.h"
#include "ASteer.h"
#include "ASoundManager.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AGameController.h"
#include "TGFXFileInstanceObject.h"
#include "TGFXFileObject.h"
#include "TModel.h"
#include "TTransformObject.h"
#include "TLightingNode.h"
#include "TJPShadowFudgeNode.h"
#include "TNewDelete.h"
#include "ASaveData.h"

extern AApplication g_oTheApp;

void AVisibleUnit::SetRender(bool render)
{
    bool wasRendered = m_pAnimatableObject->IsRender();
    m_pAnimatableObject->SetRender(render, false);
    if (render != wasRendered)
    {
        OnRenderChange(render);
    }
}

void AVisibleUnit::ForceAnimationPositionUpdate()
{
    if (m_pAnimatableObject)
    {
        Toshi::TVector3 position = m_pSteer->GetPosition();
        Toshi::TVector3 facing = m_pSteer->GetFacingDir();
        m_pAnimatableObject->SetTranslateDirect(position);
        m_pAnimatableObject->SetFacingDirect(facing);
        m_pAnimatableObject->UpdateAllBones();
    }
}

void AVisibleUnit::AddComponent(AUnitComponent& component)
{
    int count = m_iNumComponents;
    m_iNumComponents++;
    AUnitComponent** components = new AUnitComponent*[count + 1];
    int i;
    for (i = 0; i < count; i++)
    {
        components[i] = m_ppComponents[i];
    }
    components[i] = &component;
    delete[] m_ppComponents;
    m_ppComponents = components;
}

int AVisibleUnit::GetComponentIndex(const Toshi::TClass& c) const
{
    for (int i = 0; i < m_iNumComponents; i++)
    {
        if (m_ppComponents[i]->GetClass().IsA(c))
        {
            return i;
        }
    }
    return -1;
}

bool AVisibleUnit::ReplaceComponent(const Toshi::TClass& c, AUnitComponent& component)
{
    for (int i = 0; i < m_iNumComponents; i++)
    {
        if (m_ppComponents[i]->GetClass() == c)
        {
            delete m_ppComponents[i];
            m_ppComponents[i] = &component;
            return true;
        }
    }
    return false;
}

void AVisibleUnit::FillAccessorCollection(AAccessorCollection& collection)
{
    collection.AddTable(GetAccessorTable(), this);
    for (int i = 0; i < m_iNumComponents; i++)
    {
        collection.AddTable(m_ppComponents[i]->GetAccessorTable(), m_ppComponents[i]);
    }
}

void AVisibleUnit::AddLoopSound(int channel)
{
    LoopSoundNode* node = new LoopSoundNode();
    node->m_iChannel = channel;
    m_oLoopSounds.InsertTail(node);
}

const Toshi::TSphere& AVisibleUnit::GetBoundingSphere() const
{
    Toshi::TVector3 position = m_pSteer->GetPosition();
    m_oBoundingSphere.Set(position, m_pAnimatableObject->GetModelInstance()->m_pInstanceNode->GetInstance()->GetGFXFile()->GetModel()->GetCoarseBoundingRadius());
    return m_oBoundingSphere;
}

void AVisibleUnit::PostDeserialiseLinkComponents()
{
    for (int i = 0; i < m_iNumComponents; i++)
    {
        m_ppComponents[i]->PostDeserialiseLink();
    }
}

void AVisibleUnit::SetSimLOD(AUnitLOD lod)
{
    int oldLOD = m_eSimLOD;
    int newLOD = lod;
    if (newLOD != oldLOD)
    {
        m_eSimLOD = lod;
        m_pSteer->SetLOD(oldLOD, newLOD);
        OnLODChange();
    }
}

void AVisibleUnit::SetLightingNode(Toshi::TLightingNode* node)
{
    Toshi::TGFXFileInstanceObject* instance = m_pAnimatableObject->GetModelInstance()->m_pInstanceNode->GetInstance();
    if (instance)
    {
        instance->GetTransformObject()->SetParent(node);
    }
}

Toshi::TResource* AVisibleUnit::GetSceneGraphNode(ShadowType shadow)
{
    bool isShadowed;
    int group;
    GetSceneGraphType(isShadowed, group);
    if (shadow == SHADOW_OFF)
    {
        isShadowed = false;
    }
    else if (shadow == SHADOW_ON)
    {
        isShadowed = true;
    }
    AGameController* controller = g_oTheApp.GetRootTask()->GetGameController();
    if (isShadowed)
    {
        return controller->GetShadowingSceneGraphGroup(group);
    }
    return controller->GetSceneGraphGroup(group);
}

void AVisibleUnit::CreateCollisionGeom()
{
    m_bCollisionGeomDirty = true;
    m_pCollisionGeom = m_pTypeInfo->m_pCollisionTemplate->CreateInstance(m_pAnimatableObject);
}

void AVisibleUnit::Imp_UpdateControl(float deltaTime)
{
    if (m_iNumComponents <= 0)
    {
        return;
    }
    for (int i = 0; i < m_iNumComponents; i++)
    {
        m_ppComponents[i]->UpdateControl(deltaTime);
    }
}

void AVisibleUnit::DeleteComponents()
{
    if (m_ppComponents)
    {
        for (int i = 0; i < m_iNumComponents; i++)
        {
            delete m_ppComponents[i];
        }
        delete[] m_ppComponents;
        m_ppComponents = 0;
        m_iNumComponents = 0;
    }
}

bool AVisibleUnit::InitialLoadSteeringObject(const Toshi::TClass& steerClass)
{
    m_pSteer = static_cast<ASteer*>(steerClass.CreateObject());
    if (!m_pSteer->Create(Toshi::TVector3::VEC_ZERO, *this, m_eSimLOD))
    {
        delete m_pSteer;
        m_pSteer = 0;
        return false;
    }
    return true;
}

void AVisibleUnit::StopAllLoopSounds()
{
    ASoundManager* sounds = g_oTheApp.GetRootTask()->GetSoundSystem();
    while (!m_oLoopSounds.IsEmpty())
    {
        sounds->StopSound(m_oLoopSounds.Tail()->m_iChannel);
        LoopSoundNode* node = m_oLoopSounds.RemoveTail();
        delete node;
    }
}

bool AVisibleUnit::StopLoopSound(int sound)
{
    ASoundManager* sounds = g_oTheApp.GetRootTask()->GetSoundSystem();
    for (Toshi::TNodeList<LoopSoundNode>::Iterator it = m_oLoopSounds.Begin(); it != m_oLoopSounds.End(); ++it)
    {
        if (sound == sounds->GetSound(it->m_iChannel))
        {
            sounds->StopSound(it->m_iChannel);
            delete m_oLoopSounds.Remove(it.Get());
            return true;
        }
    }
    return false;
}

int AVisibleUnit::GetLoopingSound(int sound)
{
    ASoundManager* sounds = g_oTheApp.GetRootTask()->GetSoundSystem();
    for (Toshi::TNodeList<LoopSoundNode>::Iterator it = m_oLoopSounds.Begin(); it != m_oLoopSounds.End(); ++it)
    {
        if (sound == sounds->GetSound(it->m_iChannel))
        {
            return it->m_iChannel;
        }
    }
    return -1;
}

void AVisibleUnit::MoveUnderSceneGraphNode(Toshi::TResource* node)
{
    m_pAnimatableObject->GetModelInstance()->m_pInstanceNode->GetInstance()->GetTransformObject()->SetParent(node);
}

void AVisibleUnit::SerialiseComponents(ASaveData& data)
{
    Toshi::TCString name;
    data.PutValue("NumComponents", m_iNumComponents);
    for (int i = 0; i < m_iNumComponents; i++)
    {
        name = Toshi::TCString(m_ppComponents[i]->GetClass().GetName());
        data.PutValue("ClassName", name);
        data.f4e12d0(m_ppComponents[i]);
    }
}

const AGeom* AVisibleUnit::GetCollisionGeom()
{
    static Toshi::TMatrix44 s_oModelToWorld(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    if (m_bCollisionGeomDirty)
    {
        m_bCollisionGeomDirty = false;
        Toshi::TMatrix44 transform;
        m_pAnimatableObject->GetModelInstance()->GetSequence()->GetTransformObject()->GetLocalMatrix(transform);
        transform.Multiply(s_oModelToWorld);
        m_pCollisionGeom->SetTransform(transform);
        m_pCollisionGeom->UpdateGeom();
    }
    return m_pCollisionGeom;
}
