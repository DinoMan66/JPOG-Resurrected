// AWallAddonPlacementState: the constructor.
#include "AStateClasses.h"

AWallAddonPlacementState::AWallAddonPlacementState(AWallManager::WALLADDON_TYPE type, const char* modelName)
    : ABuildPlacementState(modelName), m_eAddonType(type), m_bFlipped(false), m_pWall(0), m_oCentreOffset(Toshi::TVector3::VEC_ZERO), m_iNumWallPoints(0)
{
    for (int i = 0; i < 6; i++)
    {
        m_aiWallPointX[i] = 0;
        m_aiWallPointY[i] = 0;
    }
}
