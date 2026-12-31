// AWallManager: posts, exits and directions.
#include "AWallManager.h"
#include "AWallUnitNode.h"
#include "AFadeDist.h"
#include "TQList.h"
#include "TPString.h"
#include "AUnitManager.h"
#include "AUnitBuilding.h"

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

// The post where walls meet: a plain post at an end or between two walls in a line, a corner post between two walls
// at a right angle, a cross post between three or four. The direction points from the post along its first wall.
WALLTYPE AWallManager::GetPostType(unsigned int exits, Toshi::TVector3& direction, Toshi::TCString& name)
{
    unsigned int last = -1;
    int count = 0;
    for (int i = 0; i < 8; i++)
    {
        if (exits & (1 << i))
        {
            count++;
            last = i;
        }
    }
    name = "pst";
    int type = GetFirstWallType();
    switch (count)
    {
    case 1:
        name = "pst";
        type += 1;
        break;
    case 2:
        if (exits & (1 << ((last + 4) % 8)))
        {
            name = "pst";
            type += 1;
        }
        else if (exits & (1 << ((last + 6) % 8)))
        {
            name = "crn90";
            type += 2;
        }
        else if (exits & (1 << ((last + 2) % 8)))
        {
            last = (last + 2) % 8;
            name = "crn90";
            type += 2;
        }
        break;
    case 3:
        name = "crs90";
        type += 3;
        break;
    case 4:
        name = "crs90";
        type += 3;
        break;
    }
    ConvertEnumDirToVector(static_cast<eWallDirEnum>((last + 2) % 8), direction);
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

// Destroys the units of the walls and puts all walls and posts back into the list of free nodes
void AWallManager::DestroyAllUnits()
{
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    for (Toshi::TQList<AWallUnitNode>::Iterator it = m_oWallList.Begin(); it != Toshi::TQList<AWallUnitNode>::Iterator(m_oWallList.End()); ++it)
    {
        if (it->m_pAddonUnit)
        {
            unitManager->DestroyUnit(it->m_pAddonUnit);
        }
    }
    AWallUnitNode* node;
    while ((node = m_oWallList.RemoveTail()) != 0)
    {
        node->Destroy();
        m_oFreeList.InsertHead(node);
    }
    for (unsigned int i = 0; i < m_iPostListTotalLength; i++)
    {
        while ((node = m_pPostList[i].RemoveTail()) != 0)
        {
            node->Destroy();
            m_oFreeList.InsertHead(node);
        }
    }
    for (unsigned int wall = 0; wall < m_uiNumFirstWalls; wall++)
    {
        m_pFirstWalls[wall].m_pWall = m_oWallList.End();
    }
    m_iWallCount = 0;
}

// The directions go round in eight steps.  name: guess
static inline int WrapDirection(int direction)
{
    return direction - (direction & ~7);
}

// Up to four walls can meet at a post, and only at some angles
bool AWallManager::IsValidJoin(unsigned int exits, unsigned int newExits) const
{
    int last = -1;
    int count = 0;
    exits |= newExits;
    for (int i = 0; i < 8; i++)
    {
        unsigned int exit = exits & (1 << i);
        if (exit)
        {
            count++;
        }
        if (exit)
        {
            last = i;
        }
    }
    if (count > 4)
    {
        return false;
    }
    switch (count)
    {
    case 1:
        return true;
    case 2:
        if (exits & (1 << WrapDirection(last + 4)))
        {
            return true;
        }
        if (exits & (1 << WrapDirection(last + 6)))
        {
            return true;
        }
        if (exits & (1 << WrapDirection(last + 2)))
        {
            return true;
        }
        if (exits & (1 << WrapDirection(last + 5)))
        {
            return true;
        }
        if (exits & (1 << WrapDirection(last + 3)))
        {
            return true;
        }
        break;
    case 3:
        if (exits & (1 << WrapDirection(last + 4)))
        {
            if (exits & (1 << WrapDirection(last + 6)))
            {
                return true;
            }
            if (exits & (1 << WrapDirection(last + 2)))
            {
                return true;
            }
        }
        else if ((exits & (1 << WrapDirection(last + 6))) && (exits & (1 << WrapDirection(last + 2))))
        {
            return true;
        }
        break;
    case 4:
        if ((exits & (1 << WrapDirection(last + 4))) && (exits & (1 << WrapDirection(last + 2))) && (exits & (1 << WrapDirection(last + 6))))
        {
            return true;
        }
        break;
    }
    return false;
}

// The same kind of wall in the size that has the types from first to last. Inline helper: SetAllSizes repeats it.  name: guess
static inline int ConvertWallType(int type, int first, int last)
{
    if (type < first)
    {
        type += 4;
        if (type < first)
        {
            type += 4;
        }
    }
    else if (type >= last)
    {
        if (type >= 12)
        {
            if (type < 15)
            {
                type = first == 0 ? 12 : first == 4 ? 13 : 14;
            }
            else
            {
                type = first == 0 ? 15 : first == 4 ? 16 : 17;
            }
        }
        else
        {
            type -= 4;
            if (type >= last)
            {
                type -= 4;
            }
        }
    }
    return type;
}

void AWallManager::SetAllSizes(WALLSIZE size)
{
    int first;
    int last;
    switch (size)
    {
    case 0:
        first = 0;
        last = 4;
        break;
    case 1:
        first = 4;
        last = 8;
        break;
    case 2:
        first = 8;
        last = 12;
        break;
    default:
        return;
    }
    for (Toshi::TQList<AWallUnitNode>::Iterator wall = m_oWallList.Begin(); wall != Toshi::TQList<AWallUnitNode>::Iterator(m_oWallList.End()); ++wall)
    {
        wall->SetType(static_cast<WALLTYPE>(ConvertWallType(wall->m_eType, first, last)));
    }
    for (unsigned int i = 0; i < m_iPostListTotalLength; i++)
    {
        for (Toshi::TQList<AWallUnitNode>::Iterator post = m_pPostList[i].Begin(); post != Toshi::TQList<AWallUnitNode>::Iterator(m_pPostList[i].End()); ++post)
        {
            post->SetType(static_cast<WALLTYPE>(ConvertWallType(post->m_eType, first, last)));
        }
    }
}
