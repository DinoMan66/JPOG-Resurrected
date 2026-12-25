// ATreeManager: creating the trees and their buffers.
#include "ATreeManager.h"
#include "ASimJPTerrain.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AGameController.h"
#include "ATreeSceneNode.h"
#include "TLightingNode.h"
#include "TRandom.h"
#include "TNewDelete.h"
#include "TMath.h"

extern AApplication g_oTheApp;

bool ATreeManager::Create()
{
    m_oDistribution.Create("Data\\TreeDist.ini");
    CreateTreeData();
    CreateSteepnessBuffer();
    CreateDensityBuffer();
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    renderer->CreateResource(&Toshi::ATreeSceneNode::m_sClass, "TreeScene", g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(2));
    return Toshi::TTask::Create();
}

bool ATreeManager::Initialise()
{
    Toshi::THeightField* field = AParkManager::GetTerrain()->GetHeightField();
    GenererateTreeRegions(this, 1234, field->GetFieldSizeX(), field->GetFieldSizeZ(), 0, sm_iDefaultNoOfClumpingPoints, sm_iDefaultClumpingDist,
        sm_fDefaultChanceOfTreesOutsideClump, sm_fDefaultChanceOfTreesOnFlatGround, sm_fDefaultChanceOfTreesOnSteepGround,
        sm_fDefaultChanceOfAppearingHigh, sm_fDefaultNoise);
    InitializeSteepnessBuffer();
    InitializeDensityBuffer();
    return true;
}

bool ATreeManager::GetType1PointInRegion(int minX, int minZ, int maxX, int maxZ, Toshi::TVector3& position)
{
    minX >>= 4;
    minZ >>= 4;
    maxX >>= 4;
    maxZ >>= 4;
    m_iRegionMinX = minX;
    m_iRegionMinZ = minZ;
    m_iRegionMaxX = maxX;
    m_iRegionMaxZ = maxZ;
    m_iRegionX = minX;
    m_iRegionZ = minZ;
    m_unkA00 = 0;
    m_pRegionTrees = m_pType1Cache;
    return GetNextType1PointInRegion(position);
}

ATreeManager::TREEGROUP ATreeManager::GetTreeGroupEnum(const Toshi::TCString& name)
{
    for (int i = 0; i < NUM_TREEGROUPS; i++)
    {
        if (m_pGroupNames[i].CompareNoCase(name, -1) == 0)
        {
            return static_cast<TREEGROUP>(i);
        }
    }
    return TREEGROUP_NONE;
}

ATreeManager::ATreeNode* ATreeManager::CreateTreeNodeFromGroup(TREEGROUP group, unsigned int seed, const Toshi::TVector3& position)
{
    Toshi::TRandom random;
    random.SetSeed(seed);
    unsigned char tree = m_apGroupTrees[group][random.GetInt(m_aucGroupSizes[group])];
    ATreeNode* node = CreateTree(m_pTreeNames[tree]);
    node->m_ucTree = tree;
    node->m_oRotation = m_oDefaultRotation;
    node->m_oPosition = position;
    return node;
}

ATreeManager::ATreeNode* ATreeManager::CreateTreeNodeByTreeName(const Toshi::TCString& name, const Toshi::TVector3& position)
{
    unsigned char tree = 0xFF;
    int i;
    for (i = 0; i < 16; i++)
    {
        if (m_pTreeNames[i].CompareNoCase(name, -1) == 0)
        {
            tree = i;
            break;
        }
    }
    if (i == 16)
    {
        if (m_pUnk7C->CompareNoCase(name, -1) == 0)
        {
            tree = 0;
        }
        else
        {
            return 0;
        }
    }
    ATreeNode* node = CreateTree(name);
    node->m_ucTree = tree;
    node->m_oPosition = position;
    node->m_oRotation = Toshi::TQuaternion::IDENTITY;
    return node;
}

void ATreeManager::CreateSteepnessBuffer()
{
    Toshi::THeightField* field = AParkManager::GetTerrain()->GetHeightField();
    m_pSteepness = new unsigned char[field->GetFieldSectionsX() * field->GetFieldSectionsZ()];
    m_iSteepnessWidth = field->GetFieldSectionsX();
    for (unsigned int i = 0; i < field->GetFieldSectionsX() * field->GetFieldSectionsZ(); i++)
    {
        m_pSteepness[i] = 0;
    }
}

void ATreeManager::CreateDensityBuffer()
{
    Toshi::THeightField* field = AParkManager::GetTerrain()->GetHeightField();
    unsigned int height = field->GetFieldSectionsZ() * 2;
    unsigned int width = field->GetFieldSectionsX() * 2;
    m_iDensitySize = height * width;
    m_iDensityWidth = field->GetFieldSectionsX() * 2;
    m_pDensity = new unsigned char[m_iDensitySize];
    for (int i = 0; i < m_iDensitySize; i++)
    {
        m_pDensity[i] = 0xFF;
    }
}

void ATreeManager::InitializeSteepnessBuffer()
{
    Toshi::THeightField* field = AParkManager::GetTerrain()->GetHeightField();
    for (unsigned int z = 0; z < field->GetFieldSectionsZ(); z++)
    {
        for (unsigned int x = 0; x < field->GetFieldSectionsX(); x++)
        {
            CalcSteepness(x, z);
        }
    }
}

bool ATreeManager::Destroy()
{
    m_oDistribution.Destroy();
    delete[] m_pType1Trees;
    m_pType1Trees = 0;
    return true;
}

void ATreeManager::ReduceEntireDensity(unsigned int amount, bool resetCache)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    unsigned int index = 0;
    for (unsigned int z = 0; z < terrain->GetSizeZ(); z += ASimJPTerrain::s_uiTerrainUIBlockSize)
    {
        for (unsigned int x = 0; x < terrain->GetSizeZ(); x += ASimJPTerrain::s_uiTerrainUIBlockSize)
        {
            m_pDensity[index] = static_cast<unsigned char>(Toshi::TMath::Max(0, static_cast<int>(m_pDensity[index] - amount)));
            if (m_pDensity[index] == 0 && AParkManager::GetTerrain()->IsTree(x, z))
            {
                AParkManager::GetTerrain()->SetUIFlags(x, z, 0);
            }
            if (resetCache)
            {
                ResetCachePos(x, z, true);
            }
            index++;
        }
    }
}

void ATreeManager::FillCache(unsigned int x, unsigned int z, unsigned int index)
{
    unsigned int left = x * 2;
    unsigned int right = x * 2 + 1;
    unsigned int top = z * 2;
    unsigned int bottom = z * 2 + 1;
    EmptyCache(index);
    m_pType1Squares[index].Set(static_cast<unsigned short>(x), static_cast<unsigned short>(z));
    m_pType1Squares[index].SetState(1);
    FillType1Cache(index, static_cast<unsigned short>(left), static_cast<unsigned short>(top));
    FillType1Cache(index, static_cast<unsigned short>(left), static_cast<unsigned short>(bottom));
    FillType1Cache(index, static_cast<unsigned short>(right), static_cast<unsigned short>(top));
    FillType1Cache(index, static_cast<unsigned short>(right), static_cast<unsigned short>(bottom));
    FillType2Cache(index, static_cast<unsigned short>(left), static_cast<unsigned short>(top));
    FillType2Cache(index, static_cast<unsigned short>(left), static_cast<unsigned short>(bottom));
    FillType2Cache(index, static_cast<unsigned short>(right), static_cast<unsigned short>(top));
    FillType2Cache(index, static_cast<unsigned short>(right), static_cast<unsigned short>(bottom));
}
