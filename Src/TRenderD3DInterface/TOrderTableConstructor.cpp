// TOrderTable: construction and destruction. In a file of its own: both call the materials' members out of line.
#define TRENDERD3DINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TOrderTable.h"
#include "TRegMaterial.h"
#include "TRenderPacket.h"

namespace Toshi {

// All the entries are made at once and wait in the free list
TOrderTable::TOrderTable(TShader* shader, unsigned int numMaterials, unsigned int numRenderPackets)
    : m_pShader(shader),
      m_uiMaxMaterials(numMaterials),
      m_uiMaxRenderPackets(numRenderPackets),
      m_uiNumRenderPackets(0),
      m_pMaterialPool(0),
      m_pRenderPacketPool(0),
      m_pUsedMaterials(0),
      m_pUsedMaterialsSorted(0)
{
    m_pMaterialPool = new TRegMaterial[numMaterials];
    m_pRenderPacketPool = new TRenderPacket[m_uiMaxRenderPackets];
    for (unsigned int i = 0; i < m_uiMaxMaterials; i++)
    {
        m_pMaterialPool[i].SetOrderTable(this);
        m_oFreeMaterials.InsertHead(&m_pMaterialPool[i]);
    }
}

TOrderTable::~TOrderTable()
{
    if (m_pMaterialPool)
    {
        DeregisterAllMaterials();
        m_oFreeMaterials.RemoveAll();
        delete[] m_pMaterialPool;
        m_pMaterialPool = 0;
    }
    if (m_pRenderPacketPool)
    {
        delete[] m_pRenderPacketPool;
        m_pRenderPacketPool = 0;
    }
}

} // namespace Toshi
