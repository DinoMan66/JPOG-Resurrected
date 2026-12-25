// APathLayingState: the start of the path laying.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "APathLayingState.h"
#include "TNewDelete.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARoadNetwork.h"
#include "TSystem.h"

void APathLayingState::OnActivate()
{
    AScrollingState::OnActivate();
    Toshi::TVector3 focalPoint = ACameraManager::GetCameraManager()->GetActiveCamera()->GetFocalPoint();
    LockToCenter(focalPoint, 100.0f);
    if (AParkManager::GetRoadNetwork()->GetRoadCount() == 0)
    {
        m_unkE0 = true;
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0x72));
    }
    else
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x8C), static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0x72));
    }
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5704B));
    AParkManager::GetPlayerInfo()->SetMoneyPreview(0, static_cast<APlayerInfo::MoneyType>(8), Toshi::TSystem::GetLocale()->Get(0x146B));
}
