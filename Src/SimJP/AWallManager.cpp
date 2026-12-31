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
#include "ABlockPath.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "TCString.h"
#include "TFile.h"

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

// Reads the fences that the terrain has marked. A byte holds the size of the wall (from 1 on), and the index of the
// post's direction with the kind of the junction; 0 is a square without a post. The fences between the posts follow from the
// posts' exits.
void AWallManager::ReadSaveData(Toshi::TFile* file)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    unsigned int sizeX = terrain->GetHeightField()->GetFieldSizeX();
    unsigned int sizeZ = terrain->GetHeightField()->GetFieldSizeZ();
    for (int z = 4; z < static_cast<int>(sizeZ); z += ASimJPTerrain::s_uiTerrainUIBlockSize)
    {
        for (int x = 4; x < static_cast<int>(sizeX); x += ASimJPTerrain::s_uiTerrainUIBlockSize)
        {
            unsigned int flags = terrain->GetUIFlags(x, z);
            SetRenderBufDirty(x, z);
            if (flags == ASimJPTerrain::s_uiFence)
            {
                unsigned char data;
                file->Read(&data, 1);
                if (data)
                {
                    Toshi::TVector2 position(static_cast<float>(x), static_cast<float>(z));
                    m_eCurWallSize = static_cast<WALLSIZE>((data & 3) - 1);
                    int junction = data >> 2;
                    eWallDirEnum direction = static_cast<eWallDirEnum>(junction & 7);
                    unsigned char exits;
                    if (junction < 8)
                    {
                        exits = RotateExitsFromTop(0x01, static_cast<eWallDirEnum>(junction));
                    }
                    else if (junction < 16)
                    {
                        exits = RotateExitsFromTop(0x11, static_cast<eWallDirEnum>(junction - 8));
                    }
                    else if (junction < 24)
                    {
                        exits = RotateExitsFromTop(0x41, static_cast<eWallDirEnum>(junction - 16));
                    }
                    else if (junction < 32)
                    {
                        exits = RotateExitsFromTop(0x21, static_cast<eWallDirEnum>(junction - 24));
                    }
                    else if (junction < 40)
                    {
                        exits = RotateExitsFromTop(0x45, static_cast<eWallDirEnum>(junction - 32));
                    }
                    else
                    {
                        exits = RotateExitsFromTop(0x55, static_cast<eWallDirEnum>(junction - 40));
                    }
                    if (exits)
                    {
                        CreatePostUnit(position, direction, direction, exits);
                    }
                    else
                    {
                        terrain->SetUIFlags(x, z, 0);
                    }
                }
            }
        }
    }

    Toshi::TVector3 direction;
    direction.y = 0.0f;
    Toshi::TCString name;
    Toshi::TCString diagonal("sct45");
    Toshi::TCString straight("sct90");
    int type = 0;
    for (unsigned int i = 0; i < static_cast<unsigned int>(m_iPostListTotalLength); i++)
    {
        for (Toshi::TQList<AWallUnitNode>::Iterator it = m_pPostList[i].Begin(); it != m_pPostList[i].End();)
        {
            AWallUnitNode* node = it;
            ++it;
            // The third character of the name is the wall size, from '1' on
            unsigned int size = static_cast<unsigned char>(sm_aszWallNames[node->m_eType].GetString(0)[2] - '1');
            switch (size)
            {
            case 0:
                type = 0;
                break;
            case 1:
                type = 4;
                break;
            case 2:
                type = 8;
                break;
            }
            if (node->m_uiFlags & 1)
            {
                name = m_asWallSections[size] + straight;
                direction.x = ABlockPath::m_avDir[0].x;
                direction.z = ABlockPath::m_avDir[0].y;
                Toshi::TVector3 position = node->m_oPosition;
                position.Add(direction * 4.0f);
                AWallUnitNode* fence = AddWall(static_cast<WALLTYPE>(type), position, direction);
                fence->SetExits(0x11);
                fence->m_eDir = static_cast<eWallDirEnum>(0);
                SetFenceHeight(fence);
                AWallUnitNode* firstPost = 0;
                AWallUnitNode* secondPost = 0;
                GetJoiningPosts(fence, firstPost, secondPost);
            }
            if (node->m_uiFlags & 4)
            {
                name = m_asWallSections[size] + straight;
                direction.x = ABlockPath::m_avDir[2].x;
                direction.z = ABlockPath::m_avDir[2].y;
                Toshi::TVector3 position = node->m_oPosition;
                position.Add(direction * 4.0f);
                AWallUnitNode* fence = AddWall(static_cast<WALLTYPE>(type), position, direction);
                fence->SetExits(0x44);
                fence->m_eDir = static_cast<eWallDirEnum>(2);
                SetFenceHeight(fence);
                AWallUnitNode* firstPost = 0;
                AWallUnitNode* secondPost = 0;
                GetJoiningPosts(fence, firstPost, secondPost);
            }
        }
    }
    for (unsigned int j = 0; j < static_cast<unsigned int>(m_iPostListTotalLength); j++)
    {
        for (Toshi::TQList<AWallUnitNode>::Iterator it = m_pPostList[j].Begin(); it != m_pPostList[j].End(); ++it)
        {
            SetPostHeight(it);
        }
    }
}
