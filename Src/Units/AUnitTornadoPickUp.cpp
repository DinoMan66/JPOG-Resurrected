// AUnitTornado: picking up a unit (it calls MoveUnitsInLayerUp and InitUnitForFling out of line, so it has its own file).
#include "UnitsClasses.h"
#include "TRandom.h"

// Takes a unit off the ground and puts it into the lowest layer. With no free node left, the tornado throws out the last unit
// of its highest layer instead.
void AUnitTornado::PickUpUnit(AVisibleUnit* unit)
{
    if (!(unit->m_unk14 & AUnit::UNITFLAG_DYING))
    {
        unit->m_pSteer->Command_DisconnectFromRoadNetwork();
    }

    if (m_oFreeNodes.Count() > 0)
    {
        if (m_aLayers[0].Count() >= 4)
        {
            MoveUnitsInLayerUp(0);
        }
        if (unit->m_unk14 & AUnit::UNITFLAG_ACTIVEUNIT)
        {
            static_cast<AActiveUnit*>(unit)->SetDisplayPanic(true);
        }
        unit->SetControl(false);
        unit->SetMovement(false);
        unit->SetHashing(false);
        unit->SetHashExclude(true);

        AAnimatableObject* animatableObject = unit->GetAnimatableObject();
        animatableObject->SetUpdateModel(false);
        if (unit->m_unk14 & AUnit::UNITFLAG_ACTIVEUNIT)
        {
            animatableObject->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(17), "wrig", AAnimationRef::DEFAULT_ANIM_WEIGHT, 1.0f, -1.0f,
                                               false, AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION,
                                               AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START,
                                               AAnimationRef::DEFAULT_ANIM_END);
        }
        else if (unit->m_unk14 & AUnit::UNITFLAG_VISITOR)
        {
            animatableObject->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(17), "shke_lp", AAnimationRef::DEFAULT_ANIM_WEIGHT, 1.0f, -1.0f,
                                               false, AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION,
                                               AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START,
                                               AAnimationRef::DEFAULT_ANIM_END);
        }

        AUnitNode* node = m_oFreeNodes.RemoveHead();
        node->f100287b0();
        Toshi::TVector3 position;
        m_pSteer->GetPosition(position);
        Toshi::TVector3 unitPosition;
        unit->m_pSteer->GetPosition(unitPosition);
        node->m_oDirection = unitPosition - position;
        float distance = node->m_oDirection.Magnitude();
        node->m_oDirection.Divide(distance);

        Toshi::TRandom random;
        node->m_oUnit = unit->m_oProxy;
        node->m_unk0C = 0.0f;
        node->m_unk10 = random.GetFloat() * 4.5f + 9.0f;
        node->m_unk14 = 0.0f;
        node->m_unk50 = distance;
        node->m_unk54 = distance;
        node->m_unk18 = unitPosition.y;
        node->m_unk58 = false;
        node->m_unk5C = random.GetFloat2() * 1.5f + 4.0f;
        node->m_unk60 = random.GetFloat2() * 4.0f - 24.0f;
        node->m_unk64 = random.GetFloat2() + 3.0f;
        node->m_unk68 = random.GetFloat2() * 0.3f + 1.0f;
        node->m_unk6C = random.GetFloat2() * 0.3f + 1.0f;
        m_aLayers[0].InsertHead(node);
        return;
    }

    for (int i = NUM_LAYERS - 1; i >= 0; i--)
    {
        if (m_aLayers[i].Count() > 0)
        {
            InitUnitForFling(*m_aLayers[i].Tail(), true);
            m_oFlungUnits.InsertHead(m_aLayers[i].RemoveTail());
            return;
        }
    }
}
