// ABuildPlacementState::LoadTraits: reads what the placement of a building needs from the description of its unit type.
// the string functions are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ABuildPlacementState.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "ABuildingExit.h"
#include "PProperties.h"
#include "TNewDelete.h"
#include "TSystem.h"

bool ABuildPlacementState::LoadTraits()
{
    m_pPlacement->m_bCanRotate = false;
    if (m_pPlacement->m_oUnitName.IsEmpty())
    {
        return false;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString unitSection = pool->Get("Unit");
    static Toshi::TPCString traitsSection = pool->Get("Traits");
    static Toshi::TPCString footprintXKey = pool->Get("FootprintX");
    static Toshi::TPCString footprintYKey = pool->Get("FootprintY");
    static Toshi::TPCString buildCostKey = pool->Get("BuildCost");
    Toshi::TCString name;
    bool loaded = true;
    AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitType(pool->Get(m_pPlacement->m_oUnitName));
    if (!type)
    {
        loaded = false;
    }
    if (!type->GetUnitAttribute(m_pPlacement->m_iSizeX, footprintXKey, unitSection))
    {
        loaded = false;
    }
    if (!type->GetUnitAttribute(m_pPlacement->m_iSizeZ, footprintYKey, unitSection))
    {
        loaded = false;
    }
    m_pPlacement->m_oScreenName = type->m_oScreenName;
    if (!type->GetUnitAttribute(m_pPlacement->m_uiCost, buildCostKey, traitsSection))
    {
        loaded = false;
    }

    const PProperties* building = type->GetSubSection("Building");
    m_pPlacement->m_iNumExits = 0;
    if (loaded == true && building)
    {
        Toshi::TPCString linkTo;
        linkTo = Toshi::TPCString();
        int roadAttachment = 0;
        if (AUnitFactoryUnitType::GetUnitAttribute(roadAttachment, "RoadAttachment", building) && roadAttachment > 0)
        {
            m_pPlacement->m_unk48 = true;
        }
        // The first building of a pair names the one that is placed after it
        if (m_pPlacement == &m_oGhostPlacement)
        {
            AUnitFactoryUnitType::GetUnitAttribute(linkTo, "LinkTo", building);
            m_oPlacement.m_oUnitName = linkTo.GetCString().GetString(0);
            AUnitFactoryUnitType::GetUnitAttribute(m_oGhostPlacement.m_unk44, "MaxLinkDistanceSq", building);
        }
        int numExits = 0;
        AUnitFactoryUnitType::GetUnitAttribute(numExits, "NumExits", building);
        AUnitFactoryUnitType::GetUnitAttribute(numExits, "NumPlacementExits", building);
        if (numExits > 0)
        {
            // Exits with the flags 0x01 or 0x20 are not shown when the building is placed
            for (int i = 0; i < numExits; i++)
            {
                const PProperties* exitSection = AUnitFactoryUnitType::GetSubSection("Exit", i, building);
                if (!exitSection)
                {
                    loaded = false;
                    break;
                }
                int flags = 0;
                AUnitFactoryUnitType::GetUnitAttribute(flags, "Flags", exitSection);
                if (!(flags & 0x01) && !(flags & 0x20))
                {
                    m_pPlacement->m_iNumExits++;
                }
            }
            if (m_pPlacement->m_iNumExits > 0)
            {
                m_pPlacement->m_pExits = new PlacementExit[m_pPlacement->m_iNumExits];
                int exitIndex = 0;
                for (int j = 0; j < numExits; j++)
                {
                    const PProperties* exitSection = AUnitFactoryUnitType::GetSubSection("Exit", j, building);
                    if (!exitSection)
                    {
                        loaded = false;
                        break;
                    }
                    int flags = 0;
                    AUnitFactoryUnitType::GetUnitAttribute(flags, "Flags", exitSection);
                    Toshi::TPCString exitType;
                    AUnitFactoryUnitType::GetUnitAttribute(exitType, "Type", exitSection);
                    ABuildingExit::AddTypeFlags(exitType, flags);
                    Toshi::TPCString optionalFlags;
                    AUnitFactoryUnitType::GetUnitAttribute(optionalFlags, "OptionalFlags", exitSection);
                    ABuildingExit::AddOptionalFlags(optionalFlags, flags);
                    if (!(flags & 0x01) && !(flags & 0x20))
                    {
                        int direction;
                        if (flags & 0x18)
                        {
                            direction = 9;
                        }
                        else if (flags & 0x40)
                        {
                            direction = (flags & 0x400) ? 4 : 0;
                        }
                        else if (flags & 0x80)
                        {
                            direction = (flags & 0x400) ? 5 : 1;
                        }
                        else if (flags & 0x100)
                        {
                            direction = (flags & 0x400) ? 6 : 2;
                        }
                        else if (flags & 0x200)
                        {
                            direction = (flags & 0x400) ? 7 : 3;
                        }
                        else
                        {
                            direction = 8;
                        }
                        int x = 0;
                        int z = 0;
                        AUnitFactoryUnitType::GetUnitAttribute(x, "PosX", exitSection);
                        AUnitFactoryUnitType::GetUnitAttribute(z, "PosY", exitSection);
                        m_pPlacement->m_pExits[exitIndex].m_iX = x;
                        m_pPlacement->m_pExits[exitIndex].m_iZ = z;
                        m_pPlacement->m_pExits[exitIndex].m_iDirection = direction;
                        exitIndex++;
                    }
                }
            }
            int rotatePlacement;
            if (AUnitFactoryUnitType::GetUnitAttribute(rotatePlacement, "RotatePlacement", building))
            {
                m_pPlacement->m_bCanRotate = rotatePlacement != 0;
            }
            else
            {
                m_pPlacement->m_bCanRotate = m_pPlacement->m_iNumExits > 0;
            }
        }
    }
    return loaded;
}
