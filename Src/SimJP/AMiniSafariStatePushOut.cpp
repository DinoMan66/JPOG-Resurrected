// AMiniSafariState::PushOutOfGeometry: moves the car out of what it has got stuck in.
#include "AMiniSafariState.h"
#include "AGeom.h"
#include "AGeomIntersectResult.h"
#include "AParkManager.h"
#include "APrimSphere.h"
#include "ASimJPTerrain.h"
#include "ASteer.h"
#include "AUnit.h"
#include "AUnitHash.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

// Two spheres, one at each end of the car, stand for its shape. True when the car has been moved to an empty square.
bool AMiniSafariState::PushOutOfGeometry()
{
    unsigned int count = 0;
    Toshi::TVector3 position = GetOwner()->GetSteer().GetPosition();
    AProxUnit* units = AUnitManager::GetUnitManager()->VicinityHashCompare(position, 20.0f, count, false, 500, false, 0);
    AGeomIntersectResult result;
    static APrimSphere sphere(1.7f);

    Toshi::TQuaternion facing;
    facing.SetVectorDirection(GetOwner()->GetSteer().GetFacingDir(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
    Toshi::TMatrix44 transform;
    transform.SetFromQuaternion(facing);
    transform.SetTranslate(position.x, position.y, position.z);
    static Toshi::TVector3 frontOffset(0.0f, -1.0f, 1.2f);
    static Toshi::TVector3 backOffset(0.0f, -1.0f, -1.2f);

    AGeom front(&sphere, g_8b09c0);
    Toshi::TMatrix44 sphereTransform = transform;
    sphereTransform.Translate(frontOffset);
    front.SetTransform(sphereTransform);
    sphereTransform = transform;
    sphereTransform.Translate(backOffset);
    AGeom back(&sphere, g_8b09c0);
    back.SetTransform(sphereTransform);

    bool stuck = false;
    for (unsigned int i = 0; i < count; i++)
    {
        AUnit* unit = units[i].m_pUnit;
        if (unit && unit->IsBuilding() == true)
        {
            const AGeom* geom = unit->GetCollisionGeom();
            if (geom->FindIntersect(&front, result) == true || geom->FindIntersect(&back, result) == true)
            {
                stuck = true;
            }
        }
    }
    if (stuck == true)
    {
        unsigned int x = 4;
        unsigned int z = 4;
        if (FindEmptyUISquare(position, x, z) == true)
        {
            position.x = static_cast<float>(static_cast<int>(x));
            position.z = static_cast<float>(static_cast<int>(z));
            position.y = -AParkManager::GetTerrain()->GetHeightField()->GetHeight(position.x, position.z);
            GetOwner()->GetSteer().SetPosition(position);
            return true;
        }
    }
    return false;
}
