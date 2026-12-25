// AAuxAestheticComponent (SimJP.exe): the constructor.
#include "AComponentClasses.h"
#include "TMath.h"

AAuxAestheticComponent::AAuxAestheticComponent()
    : AUnitComponent(true), m_aItems(10), m_fPlayCheckPeriod(Toshi::TMath::MAXFLOAT), m_fPlayCheckChance(-1.0f), m_fLastPlayCheck(0.0f)
{
}
