// AInteriorAnimatingPathData: the settings of an animated path inside a building.
#include "AInteriorAnimatingPathData.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AInteriorAnimatingPathData)

const TClass& AInteriorAnimatingPathData::GetPathClass()
{
    return AInteriorAnimatingPath::m_sClass;
}
