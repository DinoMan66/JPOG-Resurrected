// AGameController: saving the game.
#include "AGameController.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AApplication g_oTheApp;

bool AGameController::Serialise(ASaveData& data)
{
    m_pUnitManager->SerialiseUID(data);
    data.f472d90(GetParkManager());
    data.f472d00(g_oTheApp.GetRootTask()->GetCameraManager());
    data.f472c70(m_pUnitManager);
    return true;
}
