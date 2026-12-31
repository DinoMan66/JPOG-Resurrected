// ARoadPoint: the models next to it and its intersection.
#include "ARoadPoint.h"
#include "ADebugProfile.h"
#include "AFadeDist.h"
#include "AGameController.h"
#include "TSystem.h"
#include "TLightingNode.h"
#include "TTerrainInterface.h"
#include "TTransformObject.h"
#include "TGFXFileInstanceObject.h"
#include "ARoadSegment.h"
#include "ARoadNetwork.h"
#include "ARoadAddonType.h"
#include "AInstanceNode.h"
#include "AUnitBuilding.h"
#include "AParkManager.h"
#include "AParticles.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AAnimationSystem.h"
#include "AModelRepos.h"
#include "AUnitFactoryUnitType.h"
#include "TMath.h"
#include "TNewDelete.h"

extern "C" double __cdecl atan2(double y, double x);

extern AApplication g_oTheApp;

ARoadAddonType* ARoadPoint::GetAddonType()
{
    int index = GetAddonIndex();
    if (index != -1)
    {
        return ARoadNetwork::GetRoadNetwork()->GetRoadAddonType(index);
    }
    return 0;
}

Toshi::TGFXFileInstanceObject* ARoadPoint::GetAddonObject()
{
    if (m_pAddon && m_pAddon->m_pInstance->m_pModel)
    {
        return m_pAddon->m_pInstance->GetInstance();
    }
    return 0;
}

void __stdcall ARoadPoint::DestroyAllAddonModels()
{
    m_aoVisibleAddons[0].DeleteAll();
    m_aoVisibleAddons[1].DeleteAll();
    m_oFreeNodes.DeleteAll();
}

// Gives back the models that were visible the last time and are not any more.
void __stdcall ARoadPoint::EndUpdateRenderPoints()
{
    Toshi::TNodeList<ARoadAddonNode>& addons = m_aoVisibleAddons[!m_iActiveVisibleList];
    if (addons.Count() == 0)
    {
        return;
    }
    AModelRepos* modelRepos = g_oTheApp.GetRootTask()->GetAnimationSystem()->GetModelRepos();
    ARoadNetwork* network = ARoadNetwork::GetRoadNetwork();
    ARoadAddonNode* addon = addons.RemoveHead();
    while (addon)
    {
        ARoadAddonType* type = network->GetRoadAddonType(addon->m_cType);
        m_oFreeNodes.InsertTail(addon);
        addon->m_pInstance = modelRepos->RemoveInvisibleModel(addon->m_pInstance);
        if (type->GetParticleType() != 11 && AParkManager::GetGroupFlares())
        {
            AParkManager::GetGroupFlares()->f6bb4d0(type->GetParticleType(), addon->m_ucParticle);
            addon->m_ucParticle = g_d52e10;
        }
        addon = addons.RemoveHead();
    }
}

void ARoadPoint::RemoveIntersectionIfNotNeeded()
{
    if (m_pIntersection && m_oSegments.Count() <= 2 && m_pIntersection->GetNumBuildings() == 0)
    {
        MarkNeighboursAsChanged();
        delete m_pIntersection;
        m_pIntersection = 0;
    }
}

void ARoadPoint::SetAddonPiece(int index, AInstanceNode* instance)
{
    ARoadAddonType* type = ARoadNetwork::GetRoadNetwork()->GetRoadAddonType(index);
    int offset[2];
    Toshi::TVector3 direction;
    ARoadAddonType::PositionStyle style = type->GetPositionStyle();
    DetermineAddonPosition(offset, direction, style);
    CreateAddonPiece(index, offset, direction, instance);
}

void ARoadPoint::UpdateAddonPosition()
{
    ARoadNetwork* network = ARoadNetwork::GetRoadNetwork();
    int index = GetAddonIndex();
    if (index == -1 || network->GetRoadAddonType(index)->GetAutoWeight() != 0)
    {
        SetAutomaticAddonPiece();
    }
    else
    {
        int offset[2];
        Toshi::TVector3 direction;
        ARoadAddonType::PositionStyle style = network->GetRoadAddonType(index)->GetPositionStyle();
        DetermineAddonPosition(offset, direction, style);
        SetAddonPosition(offset, direction);
    }
}

void ARoadPoint::DetermineCurrentAddonActualPosition(Toshi::TVector3& position, Toshi::TVector3& direction)
{
    int index = GetAddonIndex();
    ARoadAddonType* type = index != -1 ? ARoadNetwork::GetRoadNetwork()->GetRoadAddonType(index) : 0;
    int offset[2];
    ARoadAddonType::PositionStyle style = type->GetPositionStyle();
    DetermineAddonPosition(offset, direction, style);
    ConvertOffsetToPosition(offset, position);
    direction.RotateY(-Toshi::TMath::HALF_PI);
}

void ARoadPoint::ClearAddonPiece()
{
    if (m_pAddon)
    {
        ARoadAddonType* type = ARoadNetwork::GetRoadNetwork()->GetRoadAddonType(m_pAddon->m_cType);
        if (type->GetUnitFactoryType())
        {
            type->GetUnitFactoryType()->m_uiNumUnits--;
        }
        if (type->GetParticleType() != 11 && AParkManager::GetGroupFlares())
        {
            AParkManager::GetGroupFlares()->f6bb4d0(type->GetParticleType(), m_pAddon->m_ucParticle);
            m_pAddon->m_ucParticle = g_d52e10;
        }
        g_oTheApp.GetRootTask()->GetAnimationSystem()->GetModelRepos()->DeInstantiateModel(m_pAddon->m_pInstance, true);
        if (m_pAddon->IsLinked())
        {
            m_pAddon->GetList()->Remove(m_pAddon);
        }
        delete m_pAddon;
        m_pAddon = 0;
    }
}

void ARoadPoint::DeleteAllSegments()
{
    ARoadSegmentRefNode* node = m_oSegments.RemoveHead();
    while (node)
    {
        ARoadSegment* segment = node->m_pSegment;
        m_ucConnections &= ~GetSegmentDir(segment);
        segment->GetOtherEnd(this)->RemoveSegment(segment, true);
        delete node;
        node = m_oSegments.RemoveHead();
    }
}

void ARoadPoint::SetLights(Toshi::TLightingNode* lightingNode, Toshi::TLightingNode* decalLightingNode)
{
    if (m_pAddon && m_pAddon->m_pInstance)
    {
        m_pAddon->m_pInstance->GetInstance()->GetTransformObject()->SetParent(lightingNode);
    }
    if (m_unk28)
    {
        m_unk28->SetLightingNode(decalLightingNode);
    }
    if (m_pSelectionDecal)
    {
        m_pSelectionDecal->SetLightingNode(decalLightingNode);
    }
    if (m_unk30)
    {
        m_unk30->SetLightingNode(decalLightingNode);
    }
    if (m_unk34)
    {
        m_unk34->SetLightingNode(decalLightingNode);
    }
    if (m_unk38)
    {
        m_unk38->SetLightingNode(decalLightingNode);
    }
    if (m_unk3C)
    {
        m_unk3C->SetLightingNode(decalLightingNode);
    }
    if (m_unk40)
    {
        m_unk40->SetLightingNode(decalLightingNode);
    }
    if (m_unk44)
    {
        m_unk44->SetLightingNode(decalLightingNode);
    }
}

bool ARoadPoint::IsBinOnRoadPoint() const
{
    static Toshi::TPCString s_oBinName = Toshi::TSystem::GetCStringPool()->Get("Bin");
    int type = GetAddonIndex();
    if (type != -1)
    {
        if (ARoadNetwork::GetRoadNetwork()->GetRoadAddonType(type)->GetModelName() == s_oBinName)
        {
            return true;
        }
    }
    return false;
}

// Takes over the highest temptation of the roads and buildings around. true: there was something to do
bool ARoadPoint::ProcessTemptations()
{
    static ADebugProfile s_oProfile;
    AVisitorTemptation highest;
    GetHighestTemptations(highest);
    bool unfinished = (m_ucFlags & 0x80) != 0;
    if (m_pIntersection->Set(highest, unfinished) == true)
    {
        MarkNeighboursAsChanged();
        if (!unfinished)
        {
            m_ucFlags &= ~0x80;
        }
        else
        {
            m_ucFlags |= 0x80;
        }
    }
    else
    {
        m_ucFlags &= ~0x80;
        unfinished = false;
    }
    if (!unfinished)
    {
        m_ucFlags &= ~1;
    }
    return true;
}

// The addon stands at the position and faces the direction
void ARoadPoint::SetAddonPosition(const int* const offset, const Toshi::TVector3& direction)
{
    m_pAddon->m_pInstance->GetInstance()->SetVisible(true);
    Toshi::TVector3 position;
    ConvertOffsetToPosition(offset, position);
    Toshi::TTransformObject* transform = GetAddonObject()->GetTransformObject();
    transform->SetTranslate(position);
    float angle = static_cast<float>(atan2(direction.x, direction.z));
    transform->SetEuler(Toshi::TVector3(Toshi::TMath::HALF_PI, angle + Toshi::TMath::PI, 0.0f));
}

// Puts a model next to the point; without an instance of its own the type's model gives a new one
void ARoadPoint::CreateAddonPiece(int index, const int* const offset, const Toshi::TVector3& direction, AInstanceNode* instance)
{
    AModelRepos* modelRepos = g_oTheApp.GetRootTask()->GetAnimationSystem()->GetModelRepos();
    if (m_pAddon)
    {
        ClearAddonPiece();
    }
    ARoadAddonType* type = ARoadNetwork::GetRoadNetwork()->GetRoadAddonType(index);
    if (type->GetUnitFactoryType())
    {
        type->GetUnitFactoryType()->m_uiNumUnits++;
    }
    Toshi::TLightingNode* sceneGroup = g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(0);
    m_pAddon = new ARoadAddonNode;
    m_pAddon->m_cType = index;
    m_pAddon->m_ucParticle = g_d52e10;
    if (instance)
    {
        m_pAddon->m_pInstance = instance;
        m_pAddon->m_pInstance->GetInstance()->GetTransformObject()->SetParent(sceneGroup);
        m_pAddon->m_pInstance->m_pParentResource = sceneGroup;
    }
    else
    {
        m_pAddon->m_pInstance = modelRepos->InstantiateModel(type->GetModelFile(), sceneGroup);
        m_pAddon->m_pInstance = modelRepos->InstantiateVisibleModel(m_pAddon->m_pInstance);
    }
    AFadeDist::SetFadeData(m_pAddon->m_pInstance->GetInstance(), static_cast<AFadeDist::Type>(6));
    SetAddonPosition(offset, direction);
    if (m_pAddon->IsLinked())
    {
        m_pAddon->GetList()->Remove(m_pAddon);
    }
    m_aoVisibleAddons[m_iActiveVisibleList].InsertTail(m_pAddon);
}
