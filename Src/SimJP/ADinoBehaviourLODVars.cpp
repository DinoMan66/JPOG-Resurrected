// ADinoBehaviourLOD: the change of the unit variables per drive.
#include "ADinoBehaviourLOD.h"
#include "AActiveUnit.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TMath.h"

static const float s_fGeneralDecrease = -0.01f;
static const float s_fGeneralIncrease = 0.01f;
static const float s_fDefecateRate = 0.01f;
static const float s_fExhaustionRate = 0.01f;

void ADinoBehaviourLOD::UpdateGeneral(AActiveUnit* unit)
{
    float value;
    value = unit->GetVar(0) + m_fDeltaTime * s_fGeneralDecrease;
    Toshi::TMath::Clip(value, 0.0f, 1.0f);
    unit->SetVar(0, value);
    value = unit->GetVar(1) + m_fDeltaTime * s_fGeneralDecrease;
    Toshi::TMath::Clip(value, 0.0f, 1.0f);
    unit->SetVar(1, value);
    value = unit->GetVar(2) + m_fDeltaTime * s_fGeneralIncrease;
    Toshi::TMath::Clip(value, 0.0f, 1.0f);
    unit->SetVar(2, value);
    value = unit->GetVar(3) + m_fDeltaTime * s_fGeneralIncrease;
    Toshi::TMath::Clip(value, 0.0f, 1.0f);
    unit->SetVar(3, value);
}

void ADinoBehaviourLOD::UpdateDefecate(AActiveUnit* unit)
{
    float value;
    value = unit->GetVar(2) + -s_fDefecateRate * m_fDeltaTime;
    Toshi::TMath::Clip(value, 0.0f, 1.0f);
    unit->SetVar(2, value);
}

void ADinoBehaviourLOD::UpdateExhaustion(AActiveUnit* unit)
{
    float value;
    value = unit->GetVar(5) + m_fDeltaTime * s_fExhaustionRate;
    Toshi::TMath::Clip(value, 0.0f, 1.0f);
    unit->SetVar(5, value);
}

void ADinoBehaviourLOD::UpdateFlee(AActiveUnit* unit)
{
    if (m_iState != ADrivesEnumeration::DRIVE_FLEE)
    {
        if (unit->GetTargetedUnit() || unit->GetTargetedUnit())
        {
            m_iState = ADrivesEnumeration::DRIVE_FLEE;
        }
    }
}

// The fight itself was never finished: the damage and the chance are computed and thrown away
void ADinoBehaviourLOD::SimFight(AActiveUnit* unit)
{
    if (unit->HasTarget())
    {
        unit->GetTrait(1);
        g_oApplication.GetRootTask()->GetRandom().GetFloat();
    }
}
