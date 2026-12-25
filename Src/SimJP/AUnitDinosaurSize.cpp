// AUnitDinosaur: the walking speeds follow the size.
#include "AStateClasses.h"
#include "AUnitDinosaur.h"
#include "AAnimatableObject.h"

void AUnitDinosaur::SetSizeDeltaIncr(float size, float time)
{
    m_pAnimatableObject->SetModelSizeDeltaIncr(size, time);
    AAnimatableObject* animatableObject = m_pAnimatableObject;
    animatableObject->SetWalkAnimSpeed(m_unk224 / animatableObject->GetModelSize());
    animatableObject = m_pAnimatableObject;
    animatableObject->SetRunAnimSpeed(m_unk228 / animatableObject->GetModelSize());
}

void AUnitDinosaur::SetSizeDeltaDecr(float size, float time)
{
    m_pAnimatableObject->SetModelSizeDeltaDecr(size, time);
    AAnimatableObject* animatableObject = m_pAnimatableObject;
    animatableObject->SetWalkAnimSpeed(m_unk224 / animatableObject->GetModelSize());
    animatableObject = m_pAnimatableObject;
    animatableObject->SetRunAnimSpeed(m_unk228 / animatableObject->GetModelSize());
}
