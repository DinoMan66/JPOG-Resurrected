// Destructors of base classes: the derived classes call them, so they stay apart from theirs.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AAnimationSystem.h"
#include "AFollowState.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundSet.h"
#include "AGUIRenderClasses.h"
#include "AGeom.h"
#include "AMessagePopupState.h"
#include "AParamNamedType.h"
#include "AParkTime.h"
#include "APopupHudClasses.h"
#include "ARootState.h"
#include "ASimpleAnimation.h"
#include "AStaffController.h"
#include "AVisRideComponent.h"
#include "AWorldCamera.h"
#include "TNewDelete.h"
#include "ASteer.h"
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AVisFoodData.h"
#include "AUnitComponent.h"

AAnimationSystem::~AAnimationSystem()
{
}

AFollowState::~AFollowState()
{
}

AFossilHuntGroundSet::~AFossilHuntGroundSet()
{
}

AGUIPicture::~AGUIPicture()
{
}

AParamNamedType::~AParamNamedType()
{
}

AParkTime::~AParkTime()
{
}

APopupHudElement::~APopupHudElement()
{
}

ARootState::~ARootState()
{
}

ASimpleAnimation::~ASimpleAnimation()
{
}

AStaffController::~AStaffController()
{
}

AVisRideComponent::~AVisRideComponent()
{
}

AWorldCamera::~AWorldCamera()
{
    delete m_unk3AC;
}

ASteer::~ASteer()
{
}

AAccessorTable::~AAccessorTable()
{
    for (int i = 0; i < m_oAccessors.Count(); i++)
    {
        delete m_oAccessors[i];
        m_oAccessors[i] = 0;
    }
}

AVisFoodData::~AVisFoodData()
{
}

