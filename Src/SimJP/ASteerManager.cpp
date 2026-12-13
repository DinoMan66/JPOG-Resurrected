// ASteerManager: shared settings of the steering system.
#include "ASteerManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASteerManager)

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
    return m_uiLandSizeZ;
}

ASteerManager* ASteerManager::GetSteerManager()
{
    return g_85008c;
}

void ASteerManager::Visit(int node, unsigned int layer)
{
    m_piVisited[node] = m_iVisitStamp;
}

int ASteerManager::HasVisited(int node, unsigned int layer) const
{
    return m_piVisited[node] == m_iVisitStamp;
}

unsigned char ASteerManager::GetBytePassabilityRaw(int cell, unsigned int layer) const
{
    return m_apucPassability[layer][cell];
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
