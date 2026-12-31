// AUnitHatcheryDialog::UpdateFields: the chosen species' DNA, population, cost, lifespan and rating, and its model in the
// preview, which is loaded again only when the species changes.
#include "UnitsClasses.h"
#include "PGUISliderBar.h"
#include "TMath.h"
#include "TSystem.h"

void AUnitHatcheryDialog::UpdateFields()
{
    AUnitDialog::UpdateFields();
    Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    AHatcheryComponent* hatchery = (AHatcheryComponent*)static_cast<AVisibleUnit*>(GetAttachedUnit())->GetComponent(AHatcheryComponent::m_sClass);
    hatchery->RefreshDinoType();
    int dinoType = hatchery->m_iCurrentDinoType;
    if (hatchery->m_iNumberDemanded != 0)
    {
        m_pProgress->SetVisible(true);
    }
    else
    {
        m_pProgress->SetVisible(false);
    }
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();

    // Only a species that isn't special and has half its DNA or more can be bred.
    const ADinoInfo* info;
    if (dinoType == -1 || (info = dinoList->GetDinoInfo(dinoType))->IsSpecial() || info->GetDNALevel() < 50)
    {
        m_pSpeciesLabel->SetVisible(false);
        m_pDinoInfoPanel->SetVisible(false);
        m_pDinoCost->GetParameter(0).GetTLString().GetVolatileString() = L"";
        m_pRenderObject->SetVisible(false);
    }
    else
    {
        m_pSpeciesLabel->SetVisible(true);
        m_pDinoInfoPanel->SetVisible(true);
        m_pRenderObject->SetVisible(true);
        // GetSubSection and Load take the type without const, as SimJP declares them.
        AUnitFactoryUnitType* unitType = const_cast<AUnitFactoryUnitType*>(info->GetUnitTypeInfo());
        m_pDinoDNA->GetParameter(0).GetTLString().GetVolatileString().Format(L"%d%%", info->GetDNALevel());
        m_pDinoPopulation->GetParameter(0).GetTLString().GetVolatileString().Format(L"%d", info->GetPopulation());
        int cost = info->GetProductionCost(false);
        ALocale::FormatMoney(cost, m_pDinoCost->GetParameter(0).GetTLString().GetVolatileString());
        float lifeSpan = info->GetLifeSpan();
        ALocale::FormatTime(lifeSpan, m_pDinoLifespan->GetParameter(0).GetTLString().GetVolatileString());
        static_cast<PGUISliderBar*>(m_pDinoRating)->SetCurrentValue(static_cast<float>(info->GetWorth()));
        if (info != m_pShownDino)
        {
            if (unitType->GetSubSection("PreviewScene") != 0)
            {
                m_pRenderObject->Clear();
                static_cast<AGUIRenderModel*>(m_pRenderObject)->Load(unitType);
            }
            else
            {
                // Without a preview scene: the unit's model, framed by its camera radius and turned by 45 degrees
                Toshi::TPCString model;
                Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
                unitType->GetUnitAttribute(model, pool->Get("Model"), pool->Get("Animations"));
                static_cast<AGUIRenderModel*>(m_pRenderObject)->SetModel(model.GetCString().GetString(0), 0);
                float radius;
                pool = Toshi::TSystem::GetCStringPool();
                unitType->GetUnitAttribute(radius, pool->Get("CamRadius"), pool->Get("Traits"));
                static_cast<AGUIRenderModel*>(m_pRenderObject)->SetViewRadius(radius);
                Toshi::TVector3 offset(0.0f, radius * 0.1f + 0.5f, 0.0f);
                static_cast<AGUIRenderModel*>(m_pRenderObject)->SetModelOffset(offset);
                static_cast<AGUIRenderModel*>(m_pRenderObject)->SetModelAngle(Toshi::TMath::PI / 180.0f * 45.0f);
            }
        }
        m_pRenderObject->ForceModelUpdate();
        m_pShownDino = info;
    }
}
