// AMiniBalloonState: small functions.
#include "AStateClasses.h"
#include "ARootStateController.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ADefaultState.h"
#include "ASelectState.h"

extern AApplication g_oTheApp;

void AMiniBalloonState::ReturnToSelectedState()
{
    ARootStateController* controller = g_oTheApp.GetRootTask()->GetRootStateController();
    Toshi::TManagedPtr<AUnitProxy> proxy;
    AUnit* owner = GetOwner();
    controller->ReturnToState(ADefaultState::m_sClass);
    proxy = owner->m_oProxy;
    controller->TransferControl(new ASelectState(proxy));
}
