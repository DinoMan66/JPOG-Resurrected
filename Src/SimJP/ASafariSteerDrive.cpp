// ASafariSteer: driving by hand and the comments of the driver.
#include "ASafariSteer.h"
#include "AApplication.h"
#include "AConstants.h"
#include "AMissionController.h"
#include "AParkManager.h"
#include "APhotoAlbum.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "AUnitManager.h"
#include "AUnitVehicle.h"
#include "TKernelInterface.h"
#include "TScheduler.h"

extern AApplication g_oTheApp;

extern const int g_d40760[];

extern const int g_d4076c[];

extern const int g_d4077c[];

void ASafariSteer::Command_Rotate(float amount)
{
    AUnitVehicle* jeep = static_cast<AUnitVehicle*>(&GetParentUnit());
    if ((m_uiFlags & 0x20) && jeep->AreFrontTyresOnGround())
    {
        AdjustDirection(amount, g_oTheApp.GetKernel()->GetScheduler()->GetCurrentTimeDelta());
    }
}

void ASafariSteer::OnReturnToDepot()
{
    if (!AParkManager::GetPhotoAlbum()->IsPhotoAlbumDialogEnabled() && g_oTheApp.GetRootTask()->GetMissionController()->GetMissionIndex() == 0)
    {
        AParkManager::GetPhotoAlbum()->ResetAlbum(true);
    }
}

void ASafariSteer::DoBuildingCollisionVoiceOver()
{
    int sound = g_oTheApp.GetRootTask()->GetRandom().GetInt(0, 3);
    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(g_d40760[sound]);
}

void ASafariSteer::DoDinoCollisionVoiceOver()
{
    int sound = g_oTheApp.GetRootTask()->GetRandom().GetInt(0, 4);
    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(g_d4076c[sound]);
}

void ASafariSteer::DoVisitorCollisionVoiceOver()
{
    int sound = g_oTheApp.GetRootTask()->GetRandom().GetInt(0, 2);
    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(g_d4077c[sound]);
}

float ASafariSteer::DistanceToTarget(Toshi::TVector3& target)
{
    return (target - m_oPosition).MagnitudeSq();
}

void ASafariSteer::ReloadUnitSpecificData()
{
    AConstants::Initialise();
    AUnitManager::GetUnitManager()->GetUnitFactory()->ReloadIniFiles();
    LoadUnitSpecificData();
}
