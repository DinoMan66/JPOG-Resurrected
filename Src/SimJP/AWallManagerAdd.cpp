// AWallManager: puts walls, posts and add-ons into its lists and takes the posts out again.
#include "AWallManager.h"
#include "AParkManager.h"
#include "ASafariNetworkManager.h"
#include "ASimJPTerrain.h"
#include "ASteerManager.h"
#include "ATreeManager.h"
#include "AUnit.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "AUnitTraits.h"
#include "AWallUnitNode.h"
#include "TCString.h"
#include "TMath.h"

AWallUnitNode* AWallManager::AddPost(WALLTYPE type, const Toshi::TVector3& position, const Toshi::TVector3& facing)
{
    AWallUnitNode* post = m_oFreeList.RemoveHead();
    post->Init();
    post->m_eType = type;
    post->SetPosition(position);
    post->SetFacing(facing);
    unsigned int x = static_cast<unsigned int>(position.x);
    unsigned int z = static_cast<unsigned int>(position.z);
    unsigned int index = (x >> m_iPostListShift) + (z >> m_iPostListShift) * m_iPostListWidth;
    m_pPostList[index].InsertTail(post);
    g_8502b8 = true;
    AParkManager::GetTerrain()->SetUIFlags(x, z, ASimJPTerrain::s_uiFence);
    g_8502b8 = false;
    SetRenderBufDirty(x, z);
    PrecacheModel(type);
    return post;
}

AWallUnitNode* AWallManager::AddAddon(AUnitBuilding* addon, WALLTYPE type, const Toshi::TVector3& position, const Toshi::TVector3& facing)
{
    SetRenderBufDirty(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.z));
    AWallUnitNode* node = m_oFreeList.RemoveHead();
    node->m_pAddonUnit = addon;
    node->m_eType = type;
    node->SetPosition(position);
    node->SetFacing(facing);
    node->m_pAddonUnit = addon;
    InsertNewWallNode(*node);
    PrecacheModel(type);
    return node;
}

// Only the walls themselves, whose names start with a w, have a unit of their own
AWallUnitNode* AWallManager::AddWall(WALLTYPE type, const Toshi::TVector3& position, const Toshi::TVector3& facing)
{
    AWallUnitNode* wall = m_oFreeList.RemoveHead();
    wall->Init();
    const Toshi::TCString& name = sm_aszWallNames[type];
    if (name.GetString(0)[0] == 'w')
    {
        wall->m_pUnit = AUnitManager::GetUnitManager()->CreateStandAloneUnit(name);
        if (wall->m_pUnit)
        {
            wall->m_pUnit->SetPosition(position);
            wall->m_pUnit->SetFacing(facing);
            m_iWallCount++;
            float health = Toshi::TMath::MAXFLOAT;
            wall->m_pUnit->GetTypeInfo()->GetUnitAttribute(health, AUnitTraits::GetTraitString(0), "Traits");
            wall->SetHealth(health);
        }
    }
    wall->m_eType = type;
    wall->SetPosition(position);
    wall->SetFacing(facing);
    InsertNewWallNode(*wall);
    SetRenderBufDirty(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.z));
    PrecacheModel(type);
    return wall;
}

// Takes a post without walls off the terrain and gives its node back
inline void AWallManager::FreePost(AWallUnitNode* post, unsigned int x, unsigned int z)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    ASteerManager* steerManager = ASteerManager::GetSteerManager();
    ATreeManager* treeManager = AParkManager::GetTreeManager();
    g_8502b8 = true;
    terrain->SetUIFlags(static_cast<unsigned int>(post->m_oPosition.x), static_cast<unsigned int>(post->m_oPosition.z), 0);
    treeManager->ResetCacheRegion(x - 12, z - 12, x + 12, z + 12, true);
    steerManager->UpdatePathfinding(x - 4, z - 4, x + 4, z + 4, false);
    post->Remove();
    post->Destroy();
    m_oFreeList.InsertHead(post);
    g_8502b8 = false;
}

// Destroys the post itself, or the walls that meet at it: the last one takes the post with it
void AWallManager::DestroyPost(AWallUnitNode* post, bool destroyWalls)
{
    unsigned int x = static_cast<unsigned int>(post->m_oPosition.x);
    unsigned int z = static_cast<unsigned int>(post->m_oPosition.z);
    SetRenderBufDirty(x, z);
    unsigned char exits = post->GetExits();
    if (destroyWalls == true)
    {
        for (unsigned int i = 0; i < 8; i++)
        {
            if (exits & (1 << i))
            {
                DestroyWall(GetWall(x, z, static_cast<eWallDirEnum>(i), false), true, false);
            }
        }
    }
    else
    {
        FreePost(post, x, z);
    }
}

// A wall has gone: takes its direction out of the exits of the post and gives the post the model for what is left
void AWallManager::RemoveWallDirFromPost(eWallDirEnum direction, const Toshi::TVector3& position, AWallUnitNode* post)
{
    SetRenderBufDirty(static_cast<unsigned int>(post->m_oPosition.x), static_cast<unsigned int>(post->m_oPosition.z));
    if (direction == 0 || direction == 4)
    {
        if (post->m_oPosition.z <= position.z)
        {
            post->DelExits(0x01);
        }
        else
        {
            post->DelExits(0x10);
        }
    }
    else if (direction == 2 || direction == 6)
    {
        if (post->m_oPosition.x <= position.x)
        {
            post->DelExits(0x40);
        }
        else
        {
            post->DelExits(0x04);
        }
    }
    else if (direction == 1 || direction == 5)
    {
        if (post->m_oPosition.x <= position.x)
        {
            post->DelExits(0x20);
        }
        else
        {
            post->DelExits(0x02);
        }
    }
    else if (direction == 7 || direction == 3)
    {
        if (post->m_oPosition.x <= position.x)
        {
            post->DelExits(0x80);
        }
        else
        {
            post->DelExits(0x08);
        }
    }
    unsigned int numExits = post->GetNumExits();
    if (numExits > 0)
    {
        Toshi::TCString name;
        if (post->m_eType < 4)
        {
            m_eCurWallSize = static_cast<WALLSIZE>(0);
        }
        else if (post->m_eType < 8)
        {
            m_eCurWallSize = static_cast<WALLSIZE>(1);
        }
        else
        {
            m_eCurWallSize = static_cast<WALLSIZE>(2);
        }
        Toshi::TVector3 facing;
        WALLTYPE type = GetPostType(post->GetExits(), facing, name);
        post->SetFacing(facing);
        if (type != post->m_eType)
        {
            post->m_eType = type;
        }
    }
}

void AWallManager::RecalcPost(AWallUnitNode* post)
{
    SetRenderBufDirty(static_cast<unsigned int>(post->m_oPosition.x), static_cast<unsigned int>(post->m_oPosition.z));
    Toshi::TCString name;
    Toshi::TVector3 facing;
    post->m_eType = GetPostType(post->GetExits(), facing, name);
    post->SetFacing(facing);
    if (post->m_uiFlags & 0x400)
    {
        m_unk38 = true;
        SetSurroundingElectricity(post, true);
        post->m_uiFlags &= ~0x400;
    }
}

void AWallManager::PlaceGateOverSafariNetwork(Toshi::TVector2& position)
{
    SetRenderBufDirty(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.y));
    AParkManager::GetSafariNetworkManager()->PlaceGate(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.y));
}
