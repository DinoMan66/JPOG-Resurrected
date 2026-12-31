// ADinoMoveState: the end of moving a dinosaur. Apart from OnActivate, which the compiler lays out differently next to it.
#include "ASoundManager.h"
#include "ADinoMoveState.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "ARootStateController.h"
#include "AParkManager.h"
#include "ATerrainSelection.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AFeatureInfo.h"
#include "AGameController.h"
#include "AParticleSystem.h"
#include "AUnitDinosaur.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// A dinosaur that was not put down goes back to its old place
void ADinoMoveState::OnRemoval()
{
    if (m_unk110 != 3 && m_unk110 != 4)
    {
        m_pDinosaur->SetPosition(m_oStartPosition);
        ACameraManager::GetCameraManager()->GetActiveCamera()->SetFocalPoint(m_oStartPosition, false);
    }
    AParkManager::GetTerrainSelection()->Activate(false);
    AParkManager::GetParkManager()->Pause(false);
    ASoundManager::GetInstance()->StopSound(m_iHelicopterSound);
    m_iHelicopterSound = -1;
    if (m_pParticles)
    {
        g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->StopParticles(m_pParticles);
        m_pParticles = 0;
    }
    if (m_pDinosaur)
    {
        m_pDinosaur->EnableShadow(true);
    }
    AFeatureInfo* featureInfo = g_oTheApp.GetRootTask()->GetFeatureInfo();
    Toshi::TPCString saveGame = Toshi::TSystem::GetCStringPool()->Get("SaveGame");
    Toshi::TPCString loadGame = Toshi::TSystem::GetCStringPool()->Get("LoadGame");
    featureInfo->SetFeatureAllowed(saveGame, m_bSaveGameAllowed);
    featureInfo->SetFeatureAllowed(loadGame, m_bLoadGameAllowed);
    m_oFeatureLock.f53a960();
    AGameState::OnRemoval();
}
