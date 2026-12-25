// APointerController: aims at what the mouse pointer is over.
#include "ARegisteredClasses.h"
#include "AApplication.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AGUISystem.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "ATarget.h"
#include "TGUIScreen.h"

extern AApplication g_oTheApp;

void APointerController::RequestTargetPosition(ATarget& target) const
{
    Toshi::TGUIScreen* screen = AGUISystem::GetGUISystem()->GetScreen();
    Toshi::TVector2 pointer;
    ACamera::ConvertGuiScreenToRenderScreen(Toshi::TVector2(screen->GetPointerPositionX(), screen->GetPointerPositionY()), pointer);
    Toshi::TVector3 origin;
    Toshi::TVector3 direction;
    g_oTheApp.GetRootTask()->GetARenderer()->ConvertScreenCoordsToWorldCoords(g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera(), pointer,
                                                                             origin, direction);
    target.SetTargetRay(origin, direction);
}