// AWallAddonPlacementState: the traits of the addon and the squares that it needs.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStateClasses.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TLString.h"
#include "TSystem.h"

bool AWallAddonPlacementState::LoadTraits()
{
    bool loaded = ABuildPlacementState::LoadTraits();
    if (loaded)
    {
        AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitType(static_cast<const char*>(m_pPlacement->m_oUnitName));
        const PProperties* properties = type->GetSubSection("Building");
        AUnitFactoryUnitType::GetUnitAttribute(m_oCentreOffset, "CentreOffset", properties);
        AUnitFactoryUnitType::GetUnitAttribute(m_iNumWallPoints, "NumWallPoints", properties);
        for (int i = 0; i < m_iNumWallPoints; i++)
        {
            const PProperties* point = AUnitFactoryUnitType::GetSubSection("WallPoint", i, properties);
            AUnitFactoryUnitType::GetUnitAttribute(m_aiWallPointX[i], "PosX", point);
            AUnitFactoryUnitType::GetUnitAttribute(m_aiWallPointY[i], "PosY", point);
        }
    }
    return loaded;
}

void AWallAddonPlacementState::CalculateBlockFlags()
{
    ABuildPlacementState::CalculateBlockFlags();
    for (int i = 0; i < m_iNumWallPoints; i++)
    {
        int x;
        int y;
        // the wall itself does not block the addon
        switch (m_pPlacement->m_ucFacing)
        {
        case 0:
            x = m_aiWallPointX[i];
            y = m_aiWallPointY[i];
            break;
        case 1:
            x = m_pPlacement->m_cRotatedSizeX - m_aiWallPointY[i] - 1;
            y = m_aiWallPointX[i];
            break;
        case 2:
            x = m_aiWallPointX[i];
            y = m_pPlacement->m_cRotatedSizeZ - m_aiWallPointY[i] - 1;
            break;
        default:
            x = m_aiWallPointY[i];
            y = m_aiWallPointX[i];
            break;
        }
        m_pPlacement->m_iBlocked &= ~(1 << (x + y * m_pPlacement->m_cRotatedSizeX));
    }
    if (m_pPlacement->m_iBlocked == 0)
    {
        m_unk64 = Toshi::TLString();
    }
}