// AParkManager: fills the park with things to test.
#include "AParkManager.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntManager.h"
#include "TSystem.h"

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
