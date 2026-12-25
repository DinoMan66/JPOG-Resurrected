// AInteriorAnimatingPathData: the settings of an animated path inside a building.
#include "AInteriorAnimatingPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AInteriorAnimatingPathData)

const TClass& AInteriorAnimatingPathData::GetPathClass()
{
    return AInteriorAnimatingPath::m_sClass;
}
