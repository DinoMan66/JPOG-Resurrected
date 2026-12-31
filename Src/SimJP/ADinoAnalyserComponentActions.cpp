// ADinoAnalyserComponent: what the dinosaurs in the photograph are doing.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADinoAnalyserComponent.h"
#include "AUnitDinosaur.h"
#include "AAnimatableObject.h"
#include "ABehavoirSimLOD.h"
#include "AParam.h"
#include "AParams.h"
#include "TSystem.h"
#include "TNewDelete.h"

ADinoAnalyserComponent::ADinoAnalyserComponent()
    : m_unk10(2), m_unk14(5.0f), m_oDinoScores(10)
{
}

ADinoAnalyserComponent::ADinoAnalyserComponent(float range, APhotoAnalyser* analyser)
    : APhotoAnalyserComponent(range, analyser), m_unk10(2), m_unk14(5.0f), m_oDinoScores(10)
{
}

ADinoAnalyserComponent::~ADinoAnalyserComponent()
{
}

bool ADinoAnalyserComponent::IsDinoDrinking(AUnitDinosaur* dinosaur)
{
    AParams params;
    return (dinosaur->GetCurrentDrive() == 6 && dinosaur->IsInWaterArea(params).GetBool() == true) ||
           dinosaur->m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(6), false);
}

bool ADinoAnalyserComponent::IsDinoEating(AUnitDinosaur* dinosaur)
{
    return dinosaur->m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(0x1B), false) ||
           dinosaur->m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(7), false) ||
           dinosaur->m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(0x13), false) ||
           dinosaur->m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(0x19), false);
}

bool ADinoAnalyserComponent::IsDinoViolent(AUnitDinosaur* dinosaur)
{
    bool violent = dinosaur->m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(0x12), false) ||
                   dinosaur->m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(0x2A), false) ||
                   dinosaur->m_pAnimatableObject->IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(0x2D), false);
    violent |= dinosaur->GetTargetedUnit() && dinosaur->GetTargetedUnit()->IsVehicle() == true;
    return violent;
}

bool ADinoAnalyserComponent::IsDinoPlaying(AUnitDinosaur* dinosaur)
{
    Toshi::TPCString social = Toshi::TSystem::GetCStringPool()->Get("Social");
    Toshi::TCString drive(ADrivesEnumeration::GetName(dinosaur->GetCurrentDrive()));
    bool playing;
    if (drive.CompareNoCase(social.GetCString(), -1) == 0)
    {
        playing = true;
    }
    else if (dinosaur->GetCurrentDrive() == 13)
    {
        playing = true;
    }
    else
    {
        playing = false;
    }
    return playing;
}

bool ADinoAnalyserComponent::IsDinoHunting(AUnitDinosaur* dinosaur)
{
    bool hunting = dinosaur->GetCurrentDrive() == 25 || dinosaur->GetCurrentDrive() == 5 || dinosaur->GetCurrentDrive() == 16 ||
                   dinosaur->GetCurrentDrive() == 10;
    if (dinosaur->IsCarnivore() != true || hunting != true)
    {
        return false;
    }
    return true;
}

void ADinoAnalyserComponent::AddDinoScoreInfo(Toshi::TLString& name, int score)
{
    for (Toshi::TArray<DinoInfo>::Iterator it = m_oDinoScores.Begin(); it.IsValid(); ++it)
    {
        if (it->m_strName.Compare(name) == 0)
        {
            it->m_iScore += score;
            it->m_iCount++;
            return;
        }
    }
    m_oDinoScores.Add(DinoInfo(name, score));
}

bool ADinoAnalyserComponent::IsDinosaurVisible(AUnitDinosaur* dinosaur, Toshi::TPlane* planes)
{
    AVisibleGeomVisitor visitor(planes);
    dinosaur->GetCollisionGeom()->Traverse(visitor, g_8b09c0);
    return visitor.m_bVisible;
}
