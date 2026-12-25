// ARoadAddonPlacementState: the state of placing something along a road.
#include "ARoadAddonPlacementState.h"
#include "TNewDelete.h"
#include "AAnimationSystem.h"
#include "AModelRepos.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadAddonPlacementState)

void ARoadAddonPlacementState::RotateThing(int direction)
{
}

bool ARoadAddonPlacementState::CanRotateThing()
{
    return false;
}

void ARoadAddonPlacementState::OnRemoval()
{
    if (m_pModel)
    {
        SetModelVisible(false, false);
        g_oTheApp.GetRootTask()->GetAnimationSystem()->GetModelRepos()->DeInstantiateModel(m_pModel, true);
        m_pModel = 0;
    }
    ABuildPlacementState::OnRemoval();
}
