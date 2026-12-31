// AUnitBuilding: the road points in front of the exits.
#include "AUnitBuilding.h"
#include "ABuildingExit.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AParkManager.h"
#include "ARoadNetwork.h"
#include "ARoadPoint.h"
#include "ARootTask.h"
#include "ASimJPHeightField.h"
#include "ASimJPTerrain.h"

extern AApplication g_oTheApp;

// While a park is loaded the terrain is not made flat again
void AUnitBuilding::AttachPaths(FacingDirection direction)
{
    ARoadNetwork* network = AParkManager::GetRoadNetwork();
    g_oTheApp.GetRootTask()->GetGameController()->GetParkManager();
    ASimJPHeightField* heightField = static_cast<ASimJPHeightField*>(AParkManager::GetTerrain()->GetHeightField());
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        if (m_pBuildingExits[i].IsNormalRoadPoint() && m_pBuildingExits[i].IsFlagSafariRest() != true && m_pBuildingExits[i].IsSafariRoadPoint() != true)
        {
            Toshi::TVector2 position;
            DetermineRelativeRoadPosition(i, position, direction);
            bool flatten = !g_oTheApp.GetRootTask()->IsDeserialising();
            ARoadPoint* roadPoint = network->CreateRoadPoint(position, false);
            if (flatten)
            {
                network->ConnectRoadPointToNeighbours(roadPoint);
                m_pBuildingExits[i].SetRoadPoint(this, roadPoint, true);
                Toshi::TVector2 roadPosition(roadPoint->GetPosition().m_sX, roadPoint->GetPosition().m_sY);
                heightField->LevelSquareRegion(roadPosition, 8, 8, AParkManager::GetParkManager()->GetBuildingFlattenHeight(),
                                               ASimJPHeightField::sm_fDefaultDeformRatio, 0.0f);
                roadPoint->BuildDecals();
            }
            else
            {
                m_pBuildingExits[i].SetRoadPoint(this, roadPoint, false);
                network->ConnectRoadPointToNeighbours(roadPoint);
                roadPoint->BuildDecals();
            }
        }
    }
}
