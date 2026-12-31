// APathLayingState: the decals that show the path.
#include "APathLayingState.h"
#include "AParkManager.h"
#include "ARoadPoint.h"
#include "ASimJPTerrain.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ARootTask.h"
#include "ATerrainSelection.h"

extern AApplication g_oTheApp;

APathLayingState::APathLayingState(ARoadPoint* roadPoint)
    : m_oCursorPosition(0.0f, 0.0f), m_oStartPosition(0.0f, 0.0f), m_usFlags(0), m_pAddPos(0), m_unkE0(false)
{
    for (int i = 0; i < NUM_DECALS; i++)
    {
        m_oFreeDecals.InsertHead(new ADecalNode());
    }
    if (roadPoint)
    {
        m_oStartPosition = Toshi::TVector2(roadPoint->m_oPosition.m_sX, roadPoint->m_oPosition.m_sY);
        m_usFlags |= 1;
    }
}

APathLayingState::~APathLayingState()
{
    DestroyAllPathDecals();
    m_oDecals.DeleteAll();
    m_oFreeDecals.DeleteAll();
}

void APathLayingState::DestroyAllPathDecals()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TNodeList<ADecalNode>::Iterator it = m_oDecals.Begin();
    while (it != Toshi::TNodeList<ADecalNode>::Iterator(m_oDecals.End()))
    {
        ADecalNode* node = it.Get();
        ++it;
        terrain->DestroyDecal(node->m_pDecal);
        node->Reset();
        m_oDecals.Remove(node);
        m_oFreeDecals.InsertTail(node);
    }
    ResetAddPos();
}

void APathLayingState::AddDecal(float x, float z, PATHDIR direction, const Toshi::TVector3& colour, bool unk)
{
    ATerrainSelection* terrainSelection = AParkManager::GetTerrainSelection();
    AGameController* gameController = g_oTheApp.GetRootTask()->GetGameController();
    int rotation;
    switch (direction)
    {
    case 1:
        rotation = 2;
        break;
    case 2:
        rotation = 1;
        break;
    case 3:
        rotation = 3;
        break;
    default:
        rotation = 0;
        break;
    }
    terrainSelection->AddUIFootPrint(static_cast<unsigned int>(x), static_cast<unsigned int>(z), static_cast<ATerrainSelection::eUIRot>(rotation),
                                     2.0f, colour, gameController->GetMaterial(4));
}
