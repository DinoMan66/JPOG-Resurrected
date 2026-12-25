// ASteerManager: shared settings of the steering system.
#include "ASteerManager.h"
#include "TNewDelete.h"
#include "TVector.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"

extern bool g_84c294;       // true while Initialise makes the whole map
#include <string.h>

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASteerManager)

float ASteerManager::GetOOLandScale() const
{
    return m_fOOLandScale;
}

float ASteerManager::GetLandScale() const
{
    return m_fLandScale;
}

unsigned int ASteerManager::GetLandSizeZ() const
{
    return m_iLandSizeZ;
}

ASteerManager* ASteerManager::GetSteerManager()
{
    return g_85008c;
}

void ASteerManager::Visit(int node, unsigned int layer)
{
    m_puiVisited[node] = m_uiVisitStamp;
}

int ASteerManager::HasVisited(int node, unsigned int layer) const
{
    return m_puiVisited[node] == m_uiVisitStamp;
}

unsigned char ASteerManager::GetBytePassability(int x, int y, unsigned int layer) const
{
    return m_apucPassability[layer][y * m_iPassabilityWidth + x];
}

unsigned int ASteerManager::GetLandSizeX() const
{
    return m_iPassabilityWidth;
}

float ASteerManager::GetPassabilityRaw(int cell, unsigned int layer) const
{
    return GetBytePassabilityRaw(cell, layer) * (1.0f / 254.0f);
}

bool ASteerManager::OnUpdate(float deltaTime)
{
    return TTask::OnUpdate(deltaTime);
}

// Manhattan distance between two path-finding cells.
float ASteerManager::AStarHeuristic(unsigned short fromX, unsigned short fromZ, unsigned short toX, unsigned short toZ)
{
    int dx = fromX - toX;
    int dz = fromZ - toZ;
    if (dx < 0)
    {
        dx = -dx;
    }
    if (dz < 0)
    {
        dz = -dz;
    }
    return (float)(dx + dz);
}

void ASteerManager::NewVisitID()
{
    if (m_uiVisitStamp + 1 >= m_uiVisitStamp)
    {
        m_uiVisitStamp++;
        return;
    }
    // The stamp wrapped round: skip zero and forget every old visit.
    m_uiVisitStamp += 2;
    memset(m_puiVisited, 0, m_iPassabilityWidth * sizeof(unsigned int) * m_iLandSizeZ);
}

// The centre of a path-finding cell in world units.
void ASteerManager::PFToPos(Toshi::TVector2& position, unsigned int layer, int x, int z) const
{
    position.x = (x + 0.5f) * m_fLandScale;
    position.y = (z + 0.5f) * m_fLandScale;
}

bool ASteerManager::Initialise()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    g_84c294 = true;
    UpdatePathfinding(0, 0, terrain->GetSizeX(), terrain->GetSizeZ(), false);
    g_84c294 = false;
    return true;
}

unsigned int ASteerManager::GetDebugColor(unsigned char passability)
{
    if (passability >= 0xFD)
    {
        return 0xFFFF0000;
    }
    if (passability == 0xFC || passability == 0xFB)
    {
        return 0xFFFFFF00;
    }
    if (passability == 0xFA || passability == 0xF9)
    {
        return passability == 0xF9 ? 0xFF00FF80 : 0xFF00FF00;
    }
    if (passability == 0xF0)
    {
        return 0xFFFF8040;
    }
    if (passability == 0xEF)
    {
        return 0xFF0000FF;
    }
    return 0xFF000000 | (passability << 16) | (passability << 8) | passability;
}
