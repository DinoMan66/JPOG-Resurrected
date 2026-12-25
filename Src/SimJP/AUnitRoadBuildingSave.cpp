// AUnitRoadBuilding: saving.
#include "AUnitRoadBuilding.h"
#include "ASaveData.h"
#include "ASteer.h"
#include "TMath.h"

bool AUnitRoadBuilding::Serialise(ASaveData& data)
{
    bool saved = AUnitBuilding::Serialise(data);
    Toshi::TVector3 facing = m_pSteer->GetFacingDir();
    facing.RotateY((Toshi::TMath::PI / 180.0f) * 90.0f);
    PlaceFootPrintUIFlags(true, ConvertVectorToFacing(facing));
    return saved;
}

bool AUnitRoadBuilding::Deserialise(ASaveData& data)
{
    bool loaded = AUnitBuilding::Deserialise(data);
    Toshi::TVector3 facing = m_pSteer->GetFacingDir();
    facing.RotateY((Toshi::TMath::PI / 180.0f) * 90.0f);
    PlaceFootPrintUIFlags(true, ConvertVectorToFacing(facing));
    return loaded;
}
