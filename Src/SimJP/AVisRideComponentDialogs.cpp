// AVisRideComponent: the dialogs of a ride.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisRideComponent.h"
#include "AEnclosureAnalyser.h"
#include "ARootStateController.h"

void AVisRideComponent::GetLastDinoEvent(PPropertyValue& value)
{
    AEnclosureAnalyser* analyser = GetEnclosureAnalyser();
    if (analyser)
    {
        value = analyser->GetLastDinosaurEvent();
    }
}

void AVisRideComponent::UnitExitedPath(AUnit& unit, int path)
{
    if ((unit.GetUnitFlags() & AUnit::UNITFLAG_VISITOR) && !(unit.GetUnitFlags() & 0x200))
    {
        if (path == 0)
        {
            m_iNumQueued--;
        }
        else if (path != 1)
        {
            if (path == 2)
            {
                static_cast<AVisitorInterface&>(unit).SetVisitorFlag(static_cast<AVisitorInterface::VisitorFlags>(0x10), false);
                static_cast<AVisitorInterface&>(unit).VisitorVisitedDinoAttractionBuilding(*this);
                RemoveVisitor(unit);
            }
            else
            {
                AUnitComponent::UnitExitedPath(unit, path);
            }
        }
    }
}

void AVisRideComponent::ConfirmUnitPurchase(const Toshi::TLString& message)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), message, false,
        static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
        static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    m_oPurchaseListener.Connect(&popup->m_oResponseEmitter, this, OnPurchaseMessage, 0);
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControlTemporary(popup);
}
