// ATreeManager: the squares of trees around the camera.
#include "ATreeManager.h"
#include "ASimJPTerrain.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "ASoundManager.h"
#include "TMath.h"
#include "AFadeDist.h"
#include "TRandom.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void ATreeManager::ReduceDensity(unsigned int x, unsigned int z, unsigned int amount)
{
    unsigned int index = (x >> ASimJPTerrain::s_uiTerrainUIShift) + (z >> ASimJPTerrain::s_uiTerrainUIShift) * m_iDensityWidth;
    m_pDensity[index] = Toshi::TMath::Max(0, static_cast<int>(m_pDensity[index] - amount));
    if (m_pDensity[index] == 0 && AParkManager::GetTerrain()->IsTree(x, z))
    {
        AParkManager::GetTerrain()->SetUIFlags(x, z, 0);
    }
    ResetCacheRegion(x, z, x, z, true);
}

void ATreeManager::IncreaseEntireDensity(unsigned int amount, bool update)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    int index = 0;
    for (unsigned int z = 0; z < terrain->GetHeightField()->GetFieldSizeZ(); z += ASimJPTerrain::s_uiTerrainUIBlockSize)
    {
        for (unsigned int x = 0; x < terrain->GetHeightField()->GetFieldSizeZ(); x += ASimJPTerrain::s_uiTerrainUIBlockSize)
        {
            m_pDensity[index] = Toshi::TMath::Min(255u, m_pDensity[index] + amount);
            if (update)
            {
                ResetCachePos(x, z, true);
            }
            index++;
        }
    }
}

void ATreeManager::BurnTrees(unsigned int x, unsigned int z)
{
    if (m_oFreeBurningSquares.Count() <= 0)
    {
        return;
    }
    x >>= 4;
    z >>= 4;
    for (Toshi::TNodeList<BurningSquare>::Iterator it = m_oBurningSquares.Begin(); it != m_oBurningSquares.End(); ++it)
    {
        if (it->m_usX == x && it->m_usZ == z)
        {
            return;
        }
    }
    BurningSquare* square = m_oFreeBurningSquares.RemoveHead();
    square->m_usX = x;
    square->m_usZ = z;
    square->m_unk10 = 0;
    m_oBurningSquares.InsertHead(square);
}

Toshi::TQList<ATreeManager::ATreeNode>& ATreeManager::GetType1InUISquare(int x, int z)
{
    unsigned int squareX = x >> 3;
    unsigned int squareZ = z >> 3;
    unsigned short cacheX = squareX - ((squareX >> m_iCacheShift) << m_iCacheShift);
    unsigned short cacheZ = squareZ - ((squareZ >> m_iCacheShift) << m_iCacheShift);
    int index = cacheX + cacheZ * m_usCacheWidth;
    return m_pType1Cache[index];
}

void ATreeManager::ResetCacheRegion(unsigned int minX, unsigned int minZ, unsigned int maxX, unsigned int maxZ, bool update)
{
    for (unsigned int z = minZ; z <= maxZ; z += ASimJPTerrain::s_uiTerrainUIBlockSize)
    {
        for (unsigned int x = minX; x <= maxX; x += ASimJPTerrain::s_uiTerrainUIBlockSize)
        {
            ResetCachePos(x, z, update);
        }
    }
}

int ATreeManager::GetVisibleTreeCount()
{
    int count = 0;
    for (int i = 0; i < m_iNumVisibleSquares; i++)
    {
        int type1Trees = 0;
        for (Toshi::TQList<ATreeNode>::Iterator it = m_pType1Cache[m_pVisibleSquares[i]].Begin(); it != Toshi::TQList<ATreeNode>::Iterator(m_pType1Cache[m_pVisibleSquares[i]].End()); ++it)
        {
            type1Trees++;
        }
        count += type1Trees;
        int type2Trees = 0;
        for (Toshi::TQList<ATreeNode>::Iterator other = m_pType1Cache[m_pVisibleSquares[i]].Begin(); other != Toshi::TQList<ATreeNode>::Iterator(m_pType1Cache[m_pVisibleSquares[i]].End()); ++other)
        {
            type2Trees++;
        }
        count += type2Trees;
    }
    return count;
}

void ATreeManager::AddBuildingTrees(Toshi::TQList<ATreeNode>& trees)
{
    BuildingTrees* building;
    if (m_oFreeBuildingTrees.Count() > 0)
    {
        building = m_oFreeBuildingTrees.RemoveHead();
    }
    else
    {
        building = new BuildingTrees();
    }
    building->m_pTrees = &trees;
    m_oBuildingTrees.InsertTail(building);
}

void ATreeManager::RemoveBuildingTrees(Toshi::TQList<ATreeNode>& trees)
{
    for (Toshi::TNodeList<BuildingTrees>::Iterator it = m_oBuildingTrees.Begin(); it != m_oBuildingTrees.End(); ++it)
    {
        if (it->m_pTrees == &trees)
        {
            BuildingTrees* building = m_oBuildingTrees.Remove(it.Get());
            building->m_pTrees = 0;
            m_oFreeBuildingTrees.InsertHead(building);
            return;
        }
    }
}

void ATreeManager::PlayTreeKnockSound(ATreeNode& node)
{
    const Toshi::TVector3& position = node.m_oPosition;
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    int channel = soundManager->PlaySound3D(732, position, 1, 1.0f);
    soundManager->SetPitch(channel, 1.0f + 0.15f * random.GetFloat2());
    soundManager->SetPaused(channel, false);
}

void ATreeManager::QuickRotateQuatAroundPOSZPackedAngle(Toshi::TQuaternion& rotation, signed char angle)
{
    QuickRotateQuatAroundPOSZSinCos(rotation, m_afSin[angle >> 1], m_afCos[angle >> 1]);
}

void ATreeManager::OnDeactivate()
{
    for (int i = 0; i < m_usNumCacheSquares; i++)
    {
        m_pType1Squares[i].Set(0, 0);
        m_pType1Squares[i].SetState(2);
        SetAllVisibleTo(m_pType1Cache, i, false);
        m_pType2Squares[i].Set(0, 0);
        m_pType2Squares[i].SetState(2);
        SetAllVisibleTo(m_pType2Cache, i, false);
        EmptyCache(i);
    }
}

void ATreeManager::ResetEntireCache()
{
    for (int i = 0; i < m_usNumCacheSquares; i++)
    {
        m_pType1Squares[i].Set(128, 128);
        m_pType1Squares[i].SetState(2);
        m_pType2Squares[i].Set(128, 128);
        m_pType2Squares[i].SetState(2);
        EmptyCache(i);
    }
}

void ATreeManager::ResetCachePos(unsigned int x, unsigned int z, bool update)
{
    unsigned int squareX = x >> 4;
    unsigned int squareZ = z >> 4;
    unsigned short cacheX = squareX & m_uiCacheMask;
    unsigned short cacheZ = squareZ & m_uiCacheMask;
    int index = cacheX + cacheZ * m_usCacheWidth;
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    if (squareX == m_pType1Squares[index].GetX() && squareZ == m_pType1Squares[index].GetZ())
    {
        m_pType1Squares[index].Set(128, 128);
        m_pType1Squares[index].SetState(2);
        m_pType2Squares[index].Set(128, 128);
        m_pType2Squares[index].SetState(2);
        EmptyCache(index);
    }
    if (update)
    {
        terrain->IsTree(x, z);
    }
}

void ATreeManager::EmptyCache(unsigned int index)
{
    while (!m_pType1Cache[index].IsEmpty())
    {
        ATreeNode* node = m_pType1Cache[index].RemoveHead();
        node->m_ucTree &= 0x7F;
        m_oFreeType1Trees.InsertTail(node);
    }
    while (!m_pType2Cache[index].IsEmpty())
    {
        ATreeNode* node = m_pType2Cache[index].RemoveHead();
        node->m_ucTree &= 0x7F;
        m_pFreeType2Trees[node->m_ucTree & 0x7F].InsertTail(node);
    }
    m_pType1Squares[index].SetState(2);
}

void ATreeManager::ResetInvalidColour()
{
    if (m_iInvalidX != -1 && m_iInvalidZ != -1)
    {
        unsigned short cacheX = m_iInvalidX - ((m_iInvalidX >> m_iCacheShift) << m_iCacheShift);
        unsigned short cacheZ = m_iInvalidZ - ((m_iInvalidZ >> m_iCacheShift) << m_iCacheShift);
        int index = cacheX + cacheZ * m_usCacheWidth;
        if (m_pType1Squares[index].GetX() != m_iInvalidX || m_pType1Squares[index].GetZ() != m_iInvalidZ)
        {
            m_iInvalidX = -1;
            m_iInvalidZ = -1;
            return;
        }
        for (Toshi::TQList<ATreeNode>::Iterator it = m_pType1Cache[index].Begin(); it != Toshi::TQList<ATreeNode>::Iterator(m_pType1Cache[index].End()); ++it)
        {
            it->m_ucTree &= 0x7F;
        }
        m_iInvalidX = -1;
        m_iInvalidZ = -1;
    }
}

void ATreeManager::ReinitTreeFadeDists()
{
    if (m_ppTreeModels == 0)
    {
        return;
    }
    for (int i = 0; i < 16; i++)
    {
        AFadeDist::SetFadeData(m_ppTreeModels[i]->m_pUnk00->m_pInstance, static_cast<AFadeDist::Type>(0));
    }
}
