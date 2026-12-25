// AGUIMenu: construction.
#include "AGUISystem.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AMissionController.h"

extern AApplication g_oTheApp;

AGUIMenu::AGUIMenu()
{
}

AGUIMenu::~AGUIMenu()
{
}

// Each site has its own hints
void AGUIMenu::RefreshHints()
{
    AGUIMenuItem::HintTypes type = static_cast<AGUIMenuItem::HintTypes>(g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSiteB(-1) ? 1 : 0);
    RefreshHints(GetRootItem(), type);
}
