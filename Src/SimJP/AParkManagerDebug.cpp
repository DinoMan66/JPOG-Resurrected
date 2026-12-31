// AParkManager: fills the park with things to test.
#include "AParkManager.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntManager.h"
#include "AParkInfo.h"
#include "ASimJPTerrain.h"
#include "AVisitorInterface.h"
#include "TSystem.h"

// Finds a free place of so many blocks after the current one; the block is in the two numbers
bool __stdcall f5cbfa0(int width, int height, bool checkFlat);

extern unsigned int g_8b2d30;       // the block that DebugPlaceVisitors and its like got to
extern unsigned int g_8b2d34;
extern unsigned int g_8b2d38;       // the height of the row

bool AParkManager::DebugPlaceThings(int things)
{
    bool placed = true;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    ResetFossilHunt();
    AFossilHuntGround* ground = m_pFossilHuntManager->FindHuntingGround(pool->Get("JudithRiverB"));
    ground->UnlockGround();
    ground = m_pFossilHuntManager->FindHuntingGround(pool->Get("Chenini"));
    ground->UnlockGround();
    ground = m_pFossilHuntManager->FindHuntingGround(pool->Get("TendaguruBeds"));
    ground->UnlockGround();
    ground = m_pFossilHuntManager->FindHuntingGround(pool->Get("HellCreekA"));
    ground->UnlockGround();
    ground = m_pFossilHuntManager->FindHuntingGround(pool->Get("HellCreekB"));
    ground->UnlockGround();
    m_pDNAManager->GetDinoList()->CheatGiveValidFullDNA();
    if (things & 1)
    {
        placed &= DebugPlaceBuildings();
    }
    if (things & 8)
    {
        placed &= DebugPlaceFences();
    }
    if (things & 2)
    {
        placed &= DebugPlaceRoads();
    }
    if (things & 4)
    {
        placed &= DebugPlaceVisitors();
    }
    if (things & 0x10)
    {
        placed &= DebugPlaceDinosaurs();
    }
    return placed;
}

// Fills the park with visitors, one on each free block
bool AParkManager::DebugPlaceVisitors()
{
    g_8b2d30 = 0;
    g_8b2d34 = 0;
    g_8b2d38 = 1;
    int count = m_pParkInfo->GetCurrentMaxPopulation() - m_pParkInfo->GetVisitorPopulation();
    for (int i = 0; i < count; i++)
    {
        if (!f5cbfa0(1, 1, true))
        {
            return false;
        }
        AVisitorInterface* visitor = AVisitorInterface::SpawnNewVisitor(0, -1);
        Toshi::TVector3 position(static_cast<float>(g_8b2d30 * ASimJPTerrain::s_uiTerrainUIBlockSize), 0.0f,
                                 static_cast<float>(g_8b2d34 * ASimJPTerrain::s_uiTerrainUIBlockSize));
        m_pSimJPTerrain->SafeGetHeight(position);
        visitor->SetPosition(position);
        g_8b2d30++;
    }
    return true;
}

// Fills the park with dinosaurs, one on every second free block
bool AParkManager::DebugPlaceDinosaurs()
{
    ADinoList* dinoList = m_pDNAManager->GetDinoList();
    g_8b2d30 = 0;
    g_8b2d34 = 0;
    g_8b2d38 = 1;
    int count = dinoList->GetMaxDinoPop() - dinoList->GetDinoPop();
    for (int i = 0; i < count; i++)
    {
        if (!f5cbfa0(2, 2, false))
        {
            return false;
        }
        Toshi::TVector3 position(static_cast<float>(g_8b2d30 * ASimJPTerrain::s_uiTerrainUIBlockSize), 0.0f,
                                 static_cast<float>(g_8b2d34 * ASimJPTerrain::s_uiTerrainUIBlockSize));
        m_pSimJPTerrain->SafeGetHeight(position);
        Toshi::TVector3 dinosaurPosition = position;
        dinoList->SpawnNewDinosaur(dinoList->GetRandomDinoType(), dinosaurPosition, Toshi::TVector3::VEC_POSX);
        g_8b2d30 += 2;
    }
    return true;
}
