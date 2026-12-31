// APrimWallManagerPlugin (SimJP.exe): it has no size of its own.
#include "TMath.h"
#include "TVector.h"
#include "APrimPlugins.h"
#include "AWallManager.h"

void APrimWallManagerPlugin::GetBoundingSphere(Toshi::TSphere& sphere) const
{
    sphere.Set(Toshi::TVector3::VEC_ZERO, 0.0f);
}

APrimWallManagerPlugin::APrimWallManagerPlugin(AWallManager* wallManager)
    : m_pWallManager(wallManager)
{
    for (int i = 0; i < 8; i++)
    {
        Toshi::TMatrix44 matrix = Toshi::TMatrix44::IDENTITY;
        matrix.RotateY(-Toshi::TMath::PI + AWallManager::GetModelYRot(static_cast<eWallDirEnum>(i)));
        m_aoWallTransforms[i].f64cd20(matrix);
    }
}

int APrimWallManagerPlugin::GetWallSize(int wallType) const
{
    // three sizes of wall piece, each with its own two special types
    int size = 0;
    if (wallType < 4 || wallType == 12 || wallType == 15)
    {
        size = 0;
    }
    else if (wallType < 8 || wallType == 13 || wallType == 16)
    {
        size = 1;
    }
    else if (wallType < 12 || wallType == 14 || wallType == 17)
    {
        size = 2;
    }
    return size;
}

float APrimWallManagerPlugin::FindRayIntersect(const ATransform* transform, const Toshi::TVector3& start, const Toshi::TVector3& direction, APrim::RayIntersectList& list, float length, int flags) const
{
    AWallUnitNode* node;
    return FindRayIntersect_WallNode(transform, start, direction, list, length, flags, node);
}
