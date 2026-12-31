// AWallManager::Create: the lists, the models and the costs of the walls.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_STRING_DTOR_NOT_INLINED
#include "AWallManager.h"
#include "AApplication.h"
#include "AFadeDist.h"
#include "AGameController.h"
#include "AGeom.h"
#include "AParkManager.h"
#include "APrimPlugins.h"
#include "ARootTask.h"
#include "ASimJPTerrain.h"
#include "AToshiAnimationSystem.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "AWallBlockPath.h"
#include "AWallSceneNode.h"
#include "AWallUnitNode.h"
#include "AModelRepos.h"
#include "TGFXFileInstanceObject.h"
#include "TGFXFileObject.h"
#include "TLightingNode.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include <stdio.h>

extern AApplication g_oTheApp;

bool AWallManager::Create()
{
    g_oTheApp.GetRootTask()->LoadMaterialLibrary(8);

    m_uiNumFirstWalls = (AParkManager::GetTerrain()->GetHeightField()->GetFieldSizeX() >> m_unk10) + 1;
    m_pFirstWalls = new FirstWall[m_uiNumFirstWalls];
    int i;
    for (i = 0; i < static_cast<int>(m_uiNumFirstWalls); i++)
    {
        m_pFirstWalls[i].m_pWall = m_oWallList.End();
    }

    m_iPostListShift = 6;
    Toshi::THeightField* heightField = AParkManager::GetTerrain()->GetHeightField();
    m_iPostListWidth = (heightField->GetFieldSizeX() >> m_iPostListShift) + 1;
    m_iPostListTotalLength = ((heightField->GetFieldSizeZ() >> m_iPostListShift) + 1) * m_iPostListWidth;
    m_pPostList = new Toshi::TQList<AWallUnitNode>[m_iPostListTotalLength];

    m_unk4F8 = false;
    m_pRenderBufs = new ARenderBuf[16 * 16];

    m_oWall.m_pUnit = AUnitManager::GetUnitManager()->CreateStandAloneUnit(sm_aszWallNames[0]);
    m_oWall.m_pUnit->SetPosition(Toshi::TVector3::VEC_ZERO);
    m_oWall.m_pUnit->SetFacing(Toshi::TVector3::VEC_ZERO);

    // what a post of each size costs
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString postName("wt1pst");
    Toshi::TPCString traits = pool->Get("Traits");
    Toshi::TPCString buildCost = pool->Get("BuildCost");
    Toshi::TPCString typeName;
    for (i = 0; i < 3; i++)
    {
        postName[2] = static_cast<char>('1' + i);
        typeName = pool->Get(postName);
        AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitType(typeName);
        unsigned int cost = 0;
        if (type)
        {
            type->GetUnitAttribute(cost, traits, buildCost);
        }
        m_aiBuildCost[i] = cost;
    }
    m_aiUpgradeCost[0] = m_aiBuildCost[1] - m_aiBuildCost[0];
    m_aiUpgradeCost[1] = m_aiBuildCost[2] - m_aiBuildCost[1];
    m_aiUpgradeCost[2] = m_aiBuildCost[2] - m_aiBuildCost[0];

    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    renderer->CreateResource(&Toshi::AWallSceneNode::m_sClass, "WallScene", g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(0));

    m_pCollisionPrim = new APrimWallManagerPlugin(this);
    m_pCollisionGeom = new AGeom(m_pCollisionPrim, g_8b09c0);

    for (i = 0; i < NUM_WALL_MODELS; i++)
    {
        char path[256];
        sprintf(path, "Data/Models/%s", sm_aszWallNames[i].GetString(0));
        AModel* model = g_oTheApp.GetRootTask()->GetAnimationSystem()->LoadModel(path);
        m_apWallModels[i] = model->m_pGFXFile->CreateInstance("wallmod", 0);
        AFadeDist::SetFadeData(m_apWallModels[i], static_cast<AFadeDist::Type>(1));
    }

    // the sides of the blocks in a square of the mesh
    unsigned int blocks = 512 / AWallBlockPath::sm_uiWallBlockSize;
    int effects = blocks * 8 * 8 + (blocks + 1) * 8;
    int sections = effects * 2 + 51;

    // the number of walls is rounded up to whole blocks, and every block needs posts
    unsigned int wallsPerBlock = AWallBlockPath::sm_uiWallBlockSize / ASimJPTerrain::s_uiTerrainUIBlockSize;
    unsigned int rest = static_cast<unsigned int>(m_iNumWallsAllowed) % wallsPerBlock;
    if (rest)
    {
        m_iNumWallsAllowed += wallsPerBlock - rest;
    }
    int nodes = wallsPerBlock + m_iNumWallsAllowed + (static_cast<unsigned int>(m_iNumWallsAllowed) / wallsPerBlock + 1) * (wallsPerBlock + 1);
    m_pNodes = new AWallUnitNode[nodes];
    for (i = 0; i < nodes; i++)
    {
        m_oFreeList.InsertTail(&m_pNodes[i]);
    }
    ARenderBuf::f5f12e0(sections, effects + 20);
    return true;
}
