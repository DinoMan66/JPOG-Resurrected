// AWallManager: builds and draws the fences and walls of the park.
#include "TVector.h"
#include "TLightingNode.h"
#include "TTransformObject.h"
#include "TGFXFileInstanceObject.h"
#include "AInstanceNode.h"
#include "AAnimatableObject.h"
#include "AUnitBuilding.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AWallUnitNode.h"
#include "AWallManager.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

extern bool g_850450;           // cleared by Render
extern bool g_850460;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AWallManager)

bool AWallManager::IsWallOn45DegAngle(unsigned int direction) const
{
    if ((direction & 0x55) != 0)
    {
        return true;
    }
    return false;
}

void AWallManager::PrecacheModel(WALLTYPE type)
{
}

const AGeom* AWallManager::GetCollisionGeom() const
{
    return m_pCollisionGeom;
}

void AWallManager::CheckIfValid()
{
}

void AWallManager::RenderCollisionBox(const AWallUnitNode& node)
{
}

void AWallManager::Render(Toshi::TPlane* planes, unsigned int count)
{
    if (g_850450)
    {
        g_850450 = false;
    }
    m_unk598 = count;
}

void AWallManager::SetSelectedWall(AWallUnitNode* wall, int index)
{
    if (wall)
    {
        f5f0af0(wall, index);
    }
    else
    {
        f5f0a80();
    }
    Toshi::TLightingNode* node = g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(0);
    if (m_apSelectedWalls[index] && m_apSelectedWalls[index]->m_pAddonUnit)
    {
        Toshi::TGFXFileInstanceObject* instance = m_apSelectedWalls[index]->m_pAddonUnit->GetAnimatableObject()->GetModelInstance()->GetSequence();
        if (instance)
        {
            instance->GetTransformObject()->SetParent(node);
        }
    }
    m_apSelectedWalls[index] = wall;
    if (wall && wall->m_pAddonUnit)
    {
        Toshi::TGFXFileInstanceObject* instance = wall->m_pAddonUnit->GetAnimatableObject()->GetModelInstance()->GetSequence();
        if (instance)
        {
            instance->GetTransformObject()->SetParent(g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(4));
        }
    }
}
