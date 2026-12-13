// AWallManager: builds and draws the fences and walls of the park.
#include "AWallManager.h"
#include "TNewDelete.h"

extern bool g_850460;

TOSHI_DEFINE_CLASS_FUNCTIONS(AWallManager)

Toshi::TGFXFileInstanceObject* AWallManager::GetWallModel(unsigned int model)
{
    return m_apWallModels[model];
}

bool AWallManager::UpgradeDone()
{
    return g_850460;
}

Toshi::TScene* AWallManager::GetScene()
{
    return g_850464;
}

int AWallManager::GetNumWallsAllowed()
{
    return m_iNumWallsAllowed;
}

int AWallManager::GetWallCount()
{
    return m_iWallCount;
}

float AWallManager::GetModelYRot(eWallDirEnum direction)
{
    return g_8b2a00[direction];
}

const Toshi::TQList<AWallUnitNode>* AWallManager::GetPostList()
{
    return m_pPostList;
}

int AWallManager::GetPostListTotalLength()
{
    return m_iPostListTotalLength;
}

int AWallManager::GetPostListWidth()
{
    return m_iPostListWidth;
}

void AWallManager::SetCurWallType(WALLSIZE size)
{
    m_eCurWallSize = size;
}

AWallManager::WALLSIZE AWallManager::GetCurWallSize() const
{
    return m_eCurWallSize;
}

AWallManager* AWallManager::GetWallManager()
{
    return g_850468;
}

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

void __stdcall AWallManager::ClearUpgradeFlag()
{
    g_850460 = false;
}

void AWallManager::RenderCollisionBox(const AWallUnitNode& node)
{
}
