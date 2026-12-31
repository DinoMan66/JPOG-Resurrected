// AUnitFactory::LoadCollisionGeom: reads the shapes that a type of unit collides with.
// the string functions are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitManager.h"
#include "AGeom.h"
#include "AGeomTemplate.h"
#include "APrim.h"
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "TNewDelete.h"
#include "TSystem.h"

// Not decompiled yet: they read a capsule, a sphere or a box, and the geometry with its place around it.
APrim* __stdcall f499b70(const PProperties* properties);
AGeom* __stdcall f4998e0(const PProperties* properties, APrim* prim, const Toshi::TPCString& name);

// A shape that names a bone moves with it; the spaces in the name are underscores in the model.
void AUnitFactory::LoadCollisionGeom(AUnitFactoryUnitType& type)
{
    const PProperties* section = type.GetSubSection("BoundingGeometry");
    if (section)
    {
        static Toshi::TPCString sceneRoot = Toshi::TSystem::GetCStringPool()->Get("Scene Root");
        static Toshi::TPCString boneNameKey = Toshi::TSystem::GetCStringPool()->Get("BoneName");
        static Toshi::TPCString geomMax = Toshi::TSystem::GetCStringPool()->Get("Geom_Max");
        for (Toshi::TQList<PProperties::PProperty>::Iterator it = section->Begin(); it != section->End(); ++it)
        {
            const PProperties* properties = it->GetValue()->GetProperties();
            APrim* prim = f499b70(properties);
            if (prim)
            {
                AGeom* geom = f4998e0(properties, prim, it->GetName().GetSubName());
                if (geom)
                {
                    type.m_aoPrims.Add(prim);
                    const PPropertyValue* value = properties->GetOptionalProperty(boneNameKey, PPropertyValue::TYPE_TPCSTRING);
                    if (value && value->GetTPCString() != sceneRoot)
                    {
                        Toshi::TCString boneName(value->GetTPCString().GetCString().GetString(0));
                        for (int i = 0; i < boneName.Length(); i++)
                        {
                            if (boneName[i] == ' ')
                            {
                                boneName[i] = '_';
                            }
                        }
                        type.m_pCollisionTemplate->AddBoneGeom(geom, Toshi::TSystem::GetCStringPool()->Get(boneName));
                    }
                    else
                    {
                        type.m_pCollisionTemplate->AddGeom(geom);
                    }
                }
                else
                {
                    delete prim;
                }
            }
        }
    }
}
