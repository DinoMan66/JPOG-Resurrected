// ARoadNetwork: construction and destruction.
#include "ARoadNetwork.h"
#include "ARoadAddonType.h"
#include "ARoadPoint.h"
#include "TNewDelete.h"

ARoadNetwork::ARoadNetwork()
    : m_pGrid(0), m_unk28(0.0f), m_unk2C(0.0f), m_apAddonTypes(10), m_iCurrentSquare(0), m_pCurrentPoint(0)
{
    m_iGridShift = 0;
    m_uiGridSize = 0;
    LoadAddonNames();
}

ARoadNetwork::~ARoadNetwork()
{
    DestroyRoads();
    delete[] m_pGrid;
    for (int i = 0; i < m_apAddonTypes.Count(); i++)
    {
        delete m_apAddonTypes[i];
    }
    m_apAddonTypes.Clear();
    sm_pRoadUnitType = 0;
}
