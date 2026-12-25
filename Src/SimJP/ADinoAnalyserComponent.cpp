// ADinoAnalyserComponent: the part of a building that rates dinosaurs.
#include "ADinoAnalyserComponent.h"
#include "AUnitDinosaur.h"
#include "AAnimatableObject.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinoAnalyserComponent)

const Toshi::TArray<ADinoAnalyserComponent::DinoInfo>& ADinoAnalyserComponent::GetDinoScoreArray() const
{
    return m_oDinoScores;
}

bool ADinoAnalyserComponent::IsDinoSleeping(AUnitDinosaur* dinosaur)
{
    return dinosaur->m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(5), false);
}
