// APathLayingState: the decals that show the path.
#include "APathLayingState.h"
#include "AParkManager.h"
#include "ARoadPoint.h"
#include "ASimJPTerrain.h"
#include "TNewDelete.h"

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
    while (it != m_oDecals.End())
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
