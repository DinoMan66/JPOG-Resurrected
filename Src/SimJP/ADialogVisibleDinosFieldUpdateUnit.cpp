// ADialogVisibleDinosField (SimJP.exe): the dinosaurs that can be seen from the building, by class.
#include "ADialogClasses.h"
#include "AEnclosureAnalyser.h"
#include "AUnitBuilding.h"
#include "AVisComponent.h"
#include "PPropertyValue.h"

void ADialogVisibleDinosField::Update(AUnit* unit)
{
    AUnitBuilding* building = static_cast<AUnitBuilding*>(unit)->GetMasterBuilding();
    AVisComponent* component = static_cast<AVisComponent*>(building->GetComponent(AVisComponent::m_sClass));
    AEnclosureAnalyser* analyser = component->GetEnclosureAnalyser();
    int species[4] = { 1, 0, 3, 4 };
    int individuals[4] = { 12, 0, 5, 121 };
    analyser->GetClassSpeciesCount(species);
    analyser->GetClassIndividualCount(individuals);
    for (int i = 0; i < 4; i++)
    {
        bool visible = species[i] > 0;
        m_aRows[i].m_pSpeciesCount->GetParameter(0).GetTLString().GetVolatileString().Format(L"%d", species[i]);
        m_aRows[i].m_pDinoCount->GetParameter(0).GetTLString().GetVolatileString().Format(L"%d", individuals[i]);
        m_aRows[i].m_pDinoCount->SetState(1, visible);
        m_aRows[i].m_pSpeciesCount->SetState(1, visible);
        m_aRows[i].m_pDinoIcon->SetState(1, visible);
    }
}
