// ASimJPHeightField: the nearest of the eight directions to a path.
#define SIMJPTERRAIN_EXPORTS
#include "ASimJPHeightField.h"

// The limits are the cosines of 22.5 and 67.5 degrees
void ASimJPHeightField::GetDirection(const Toshi::TVector2& from, const Toshi::TVector2& to, Toshi::TVector2& delta, float& length, eTerrainDirEnum& direction)
{
    Toshi::TVector2 xAxis(1.0f, 0.0f);
    delta = to - from;
    length = delta.Magnitude();
    delta.Normalise();
    float cosine = Toshi::TVector2::DotProduct(delta, xAxis);
    if (cosine >= 0.923879f)
    {
        delta.x = 1.0f;
        delta.y = 0.0f;
        direction = static_cast<eTerrainDirEnum>(6);
    }
    else if (cosine <= -0.923879f)
    {
        delta.x = -1.0f;
        delta.y = 0.0f;
        direction = static_cast<eTerrainDirEnum>(2);
    }
    else if (delta.y >= 0.0f && cosine >= 0.382683f)
    {
        delta.x = 1.0f;
        delta.y = 1.0f;
        direction = static_cast<eTerrainDirEnum>(7);
    }
    else if (delta.y < 0.0f && cosine >= 0.382683f)
    {
        delta.x = 1.0f;
        delta.y = -1.0f;
        direction = static_cast<eTerrainDirEnum>(5);
    }
    else if (delta.y >= 0.0f && cosine >= -0.382683f)
    {
        delta.x = 0.0f;
        delta.y = 1.0f;
        direction = static_cast<eTerrainDirEnum>(0);
    }
    else if (cosine >= -0.382683f)
    {
        delta.x = 0.0f;
        delta.y = -1.0f;
        direction = static_cast<eTerrainDirEnum>(4);
    }
    else if (delta.y >= 0.0f && cosine <= -0.382683f)
    {
        delta.x = -1.0f;
        delta.y = 1.0f;
        direction = static_cast<eTerrainDirEnum>(1);
    }
    else
    {
        delta.x = -1.0f;
        delta.y = -1.0f;
        direction = static_cast<eTerrainDirEnum>(3);
    }
}
