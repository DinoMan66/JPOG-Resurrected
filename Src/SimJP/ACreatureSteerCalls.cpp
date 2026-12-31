// ACreatureSteer functions that call other ACreatureSteer functions out of line.
#include <stdlib.h>
#include "ACreatureSteer.h"
#include "ASteerManager.h"

float ACreatureSteer::Imp_GetCollisionRadius()
{
    return GetRadius();
}

// Follows the straight line between two squares; reports the last free square before the obstruction
bool ACreatureSteer::IsPathObstructed(ASteerManager& manager, unsigned int startX, unsigned int startZ, unsigned int endX, unsigned int endZ, int& lastX, int& lastZ)
{
    unsigned int deltaX = abs(static_cast<int>(endX - startX));
    unsigned int deltaZ = abs(static_cast<int>(endZ - startZ));
    int x = startX;
    int z = startZ;
    int minorStepX = endX > startX ? 1 : -1;
    int majorStepX = minorStepX;
    int minorStepZ = endZ > startZ ? 1 : -1;
    int majorStepZ = minorStepZ;
    int denominator;
    int numerator;
    int increment;
    int length;
    if (deltaX >= deltaZ)
    {
        majorStepZ = 0;
        minorStepX = 0;
        denominator = deltaX;
        numerator = deltaX / 2;
        increment = deltaZ;
        length = deltaX + 1;
    }
    else
    {
        majorStepX = 0;
        minorStepZ = 0;
        denominator = deltaZ;
        numerator = deltaZ / 2;
        increment = deltaX;
        length = deltaZ + 1;
    }
    lastX = x;
    lastZ = z;
    for (int i = 0; i <= length; i++)
    {
        if (!manager.IsPassable(x, z, m_uiLevel, 0xFD))
        {
            return true;
        }
        lastX = x;
        lastZ = z;
        numerator += increment;
        if (numerator >= denominator)
        {
            numerator -= denominator;
            x += minorStepX;
            z += minorStepZ;
        }
        x += majorStepX;
        z += majorStepZ;
    }
    return false;
}
