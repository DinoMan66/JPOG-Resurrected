// AWorldCamera::GetCollisionOffset: keeps the camera out of the units and the walls.
#include "AWorldCamera.h"
#include "AGeom.h"
#include "AGeomIntersectResult.h"
#include "AParkManager.h"
#include "AUnit.h"
#include "AUnitHash.h"
#include "AUnitManager.h"
#include "AWallManager.h"
#include "TNewDelete.h"

// The way out of everything that the shape of the camera touches: of one unit at most, and of the walls.
Toshi::TVector3 AWorldCamera::GetCollisionOffset()
{
    if (GetFlag(static_cast<FLAGS>(0)))
    {
        return Toshi::TVector3::VEC_ZERO;
    }
    unsigned int count;
    AProxUnit* units = AUnitManager::GetUnitManager()->VicinityHashCompare(GetPosition(), 50.0f, count, false, 10, false, CanCollideWithCamera);
    AGeomIntersectResult result;
    ATransform transform(g_8b09c0);
    transform.f64f4a0(GetPosition());
    m_unk3AC->SetTransform(transform);
    m_unk3AC->UpdateGeom();
    Toshi::TVector3 offset = Toshi::TVector3::VEC_ZERO;
    for (unsigned int i = 0; i < count; i++)
    {
        AUnit* unit = units[i].m_pUnit;
        if (unit->IsHashExclude() != true && unit->IsBuilding() == true)
        {
            const AGeom* geom = unit->GetCollisionGeom();
            result.Reset();
            if (geom->FindIntersect(m_unk3AC, result))
            {
                for (Toshi::TArray<APrimIntersectResult::Contact>::Iterator it(result.GetContacts());
                     it != Toshi::TArray<APrimIntersectResult::Contact>::Iterator(&result.GetContacts()); ++it)
                {
                    offset.Add((*it).m_unk0C * (*it).m_unk18);
                }
                break;
            }
        }
    }
    const AGeom* walls = AParkManager::GetWallManager()->GetCollisionGeom();
    result.Reset();
    if (walls && walls->FindIntersect(m_unk3AC, result))
    {
        for (Toshi::TArray<APrimIntersectResult::Contact>::Iterator it(result.GetContacts());
             it != Toshi::TArray<APrimIntersectResult::Contact>::Iterator(&result.GetContacts()); ++it)
        {
            offset.Add((*it).m_unk0C * (*it).m_unk18);
        }
    }
    return offset;
}
