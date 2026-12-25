// AWallManager: posts, exits and directions.
#include "AWallManager.h"
#include "AWallUnitNode.h"
#include "AFadeDist.h"
#include "TQList.h"
#include "TPString.h"

void AWallManager::ReinitWallFadeDists()
{
    for (int i = 0; i < NUM_WALL_MODELS; i++)
    {
        if (m_apWallModels[i])
        {
            AFadeDist::SetFadeData(m_apWallModels[i], static_cast<AFadeDist::Type>(1));
        }
    }
}

void AWallManager::SafeDestroyAllPosts()
{
    if (m_pPostList)
    {
        for (unsigned int i = 0; i < m_iPostListTotalLength; i++)
        {
            const Toshi::TQList<AWallUnitNode>& posts = m_pPostList[i];
            while (!posts.IsEmpty())
            {
                DestroyPost(posts.Begin(), true);
            }
        }
    }
}

AWallUnitNode* AWallManager::GetAddonAtPos(int x, int y) const
{
    AWallUnitNode* node = GetWall(x, y, static_cast<eWallDirEnum>(0), true);
    while (node)
    {
        if (node->m_pAddonUnit)
        {
            break;
        }
        node = GetNextWall();
    }
    return node;
}

void AWallManager::ResetAllPostHeights()
{
    for (unsigned int i = 0; i < m_iPostListTotalLength; i++)
    {
        for (Toshi::TQList<AWallUnitNode>::Iterator it = m_pPostList[i].Begin(); it != Toshi::TQList<AWallUnitNode>::Iterator(m_pPostList[i].End()); ++it)
        {
            SetPostHeight(it);
        }
    }
}

void AWallManager::AddExit(unsigned int& exits, eWallDirEnum direction)
{
    switch (direction)
    {
    case 0:
        exits |= 0x01;
        break;
    case 1:
        exits |= 0x02;
        break;
    case 2:
        exits |= 0x04;
        break;
    case 3:
        exits |= 0x08;
        break;
    case 4:
        exits |= 0x10;
        break;
    case 5:
        exits |= 0x20;
        break;
    case 6:
        exits |= 0x40;
        break;
    case 7:
        exits |= 0x80;
        break;
    }
}

WALLTYPE AWallManager::CalcTypeOfFence(eWallDirEnum direction, Toshi::TCString& name)
{
    bool straight = false;
    int type = GetFirstWallType();
    if (direction == 0 || direction == 2 || direction == 4 || direction == 6)
    {
        straight = true;
    }
    if (straight)
    {
        name = "sct90";
    }
    else
    {
        name = "sct45";
    }
    return static_cast<WALLTYPE>(type);
}

void AWallManager::ConvertEnumDirToVector(eWallDirEnum direction, Toshi::TVector3& vector)
{
    float diagonal = 0.70710678f;
    vector.y = 0.0f;
    switch (direction)
    {
    case 0:
        vector.x = 0.0f;
        vector.z = 1.0f;
        break;
    case 1:
        vector.x = -diagonal;
        vector.z = diagonal;
        break;
    case 2:
        vector.x = -1.0f;
        vector.z = 0.0f;
        break;
    case 3:
        vector.x = -diagonal;
        vector.z = -diagonal;
        break;
    case 4:
        vector.x = 0.0f;
        vector.z = -1.0f;
        break;
    case 5:
        vector.x = diagonal;
        vector.z = -diagonal;
        break;
    case 6:
        vector.x = 1.0f;
        vector.z = 0.0f;
        break;
    case 7:
        vector.x = diagonal;
        vector.z = diagonal;
        break;
    }
}

unsigned char AWallManager::RotateExitsFromTop(unsigned char exits, eWallDirEnum direction)
{
    unsigned char rotated = 0;
    if (exits & 0x01)
    {
        rotated |= 1 << ((direction) & 7);
    }
    if (exits & 0x02)
    {
        rotated |= 1 << ((direction + 1) & 7);
    }
    if (exits & 0x04)
    {
        rotated |= 1 << ((direction + 2) & 7);
    }
    if (exits & 0x08)
    {
        rotated |= 1 << ((direction + 3) & 7);
    }
    if (exits & 0x10)
    {
        rotated |= 1 << ((direction + 4) & 7);
    }
    if (exits & 0x20)
    {
        rotated |= 1 << ((direction + 5) & 7);
    }
    if (exits & 0x40)
    {
        rotated |= 1 << ((direction + 6) & 7);
    }
    if (exits & 0x80)
    {
        rotated |= 1 << ((direction + 7) & 7);
    }
    return rotated;
}
