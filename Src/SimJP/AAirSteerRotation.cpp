// AAirSteer: rotation.
#include "AAirSteer.h"

void AAirSteer::ApplyRotation(float x, float y, float z)
{
    m_oRotationAccum.Add(Toshi::TVector3(x, y, z));
}
