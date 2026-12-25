// Destructors of HUD elements and pictures.
#include "AAnimatableObject.h"
#include "AFossilHuntRegionMap.h"
#include "AGUIRenderClasses.h"
#include "AJeepsLeftHUDElement.h"
#include "AMiniGameState.h"
#include "AParkStatusHudElement.h"
#include "APopupHudClasses.h"
#include "APositionArrow.h"
#include "APriceTagHudElement.h"
#include "PGUIPanel.h"
#include "TNewDelete.h"

AFossilHuntRegionMap::~AFossilHuntRegionMap()
{
    if (m_pReticle)
    {
        delete m_pReticle;
    }
}

AGUIMatLibPicture::~AGUIMatLibPicture()
{
}

AGUITextureFactory::~AGUITextureFactory()
{
}

AJeepsLeftHUDElement::~AJeepsLeftHUDElement()
{
}

AMiniGameMouseHudElement::~AMiniGameMouseHudElement()
{
}

AParkStatusHudElement::~AParkStatusHudElement()
{
}

APositionArrow::~APositionArrow()
{
    m_pAnimObject->SetRender(false, false);
    m_pAnimObject->Delete();
    m_pAnimObject = 0;
}

APriceTagHudElement::~APriceTagHudElement()
{
}

AWeatherHudElement::~AWeatherHudElement()
{
}
