// AUnitTornado: its way over the park, and the units that it carries (it calls CheckForUnitsInRange and InitUnitForFling out of line).
#include "ASimJPTerrain.h"
#include "TMath.h"
#include "UnitsClasses.h"

// The tornado goes to its target first, and wanders about once it was there. Every ten seconds it turns to a new direction.
void AUnitTornado::Imp_UpdateControl(float deltaTime)
{
    Toshi::TVector3 position;
    m_pSteer->GetPosition(position);
    m_unk29C += deltaTime;
    if (!m_unk2A4 && m_oTarget != 0 && m_oTarget->m_pUnit != 0)
    {
        Toshi::TVector3 targetPosition = m_oTarget->m_pUnit->m_pSteer->GetPosition();
        Toshi::TVector3 distance;
        distance.Subtract(targetPosition, position);
        if (distance.MagnitudeSq() < 100.0f)
        {
            m_unk2A4 = true;
        }
    }

    Toshi::THeightField* heightField = AParkManager::GetSimJPTerrain()->GetHeightField();
    float sizeX = heightField->GetFieldSizeX();
    float sizeZ = heightField->GetFieldSizeZ();
    if (m_unk29C > 10.0f)
    {
        m_unk29C = 0.0f;
        float turn = 1.0f;
        if (!m_unk2A4)
        {
            if (m_oTarget != 0 && m_oTarget->m_pUnit != 0)
            {
                turn = 0.4f;
                Toshi::TVector3 targetPosition = m_oTarget->m_pUnit->m_pSteer->GetPosition();
                Toshi::TVector3 ownPosition = m_pSteer->GetPosition();
                m_unk288.Subtract(targetPosition, ownPosition);
                m_unk288.y = 0.0f;
                float distance = m_unk288.Magnitude();
                if (distance != 0.0f)
                {
                    m_unk288.Divide(distance);
                }
                else
                {
                    m_unk288 = Toshi::TVector3::VEC_POSX;
                }
                if (distance < 200.0f)
                {
                    turn = 0.005f * distance * 0.4f;
                }
            }
            else
            {
                m_unk2A4 = true;
            }
        }
        m_unk288.RotateY(g_oTheApp.GetRootTask()->GetRandom().GetFloat2() * turn);
        m_unk27C = m_unk270;
        m_unk298 = 0.0f;

        // back from the edges of the terrain
        if (m_unk288.x > 0.0f && position.x > sizeX * 0.85f)
        {
            m_unk288.x = -m_unk288.x;
        }
        if (m_unk288.x < 0.0f && position.x < sizeX * 0.15f)
        {
            m_unk288.x = -m_unk288.x;
        }
        if (m_unk288.z > 0.0f && position.z > sizeZ * 0.85f)
        {
            m_unk288.z = -m_unk288.z;
        }
        if (m_unk288.z < 0.0f && position.z < sizeZ * 0.15f)
        {
            m_unk288.z = -m_unk288.z;
        }
    }

    if (m_unk298 < m_unk294)
    {
        m_unk298 += deltaTime;
        if (m_unk298 >= m_unk294)
        {
            m_unk270 = m_unk288;
        }
        else
        {
            m_unk270.Lerp(m_unk27C, m_unk288, m_unk298 / m_unk294);
        }
        Toshi::TVector3 facing = m_unk270;
        facing.y = 0.0f;
        facing.Normalise();
        m_pSteer->SetFacingDir(facing);
    }

    // down is +y: over water the tornado stays at the height of the surface
    position.Add(m_unk270 * (10.0f * deltaTime));
    AParkManager::GetSimJPTerrain()->SafeGetHeight(position);
    position.y = Toshi::TMath::Min(position.y, 0.0f);
    Toshi::TMath::Clip(position.x, 0.0f, sizeX - 1.0f);
    Toshi::TMath::Clip(position.z, 0.0f, sizeZ - 1.0f);
    m_pSteer->SetPosition(position);
    if (!m_unk2B8)
    {
        CheckForUnitsInRange();
    }

    bool splashing = false;
    if (position.y >= 0.0f)
    {
        m_unk2B4 += deltaTime;
        if (m_pAnimatableObject->IsRender() == true && !m_unk2B8)
        {
            splashing = true;
        }
    }
    if (splashing)
    {
        if (m_pSplashParticles == 0)
        {
            m_pSplashParticles = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->CreateSplashParticles(
                position, Toshi::TVector3::VEC_NEGY, m_pSplashSetting->m_unk78, m_pSplashSetting->m_unk7C, m_pSplashSetting->m_unk74,
                m_pSplashSetting->m_unk6C, m_pSplashSetting->m_unk70, 0.0f);
            if (m_pSplashParticles != 0)
            {
                m_pSplashSetting->vf1(m_pSplashParticles);
                m_pSplashParticles->SetMaterial(7);
                m_pSplashParticles->vf27(this);
                ALocator* locator = m_pAnimatableObject->GetLocatorSet()->GetLocator("D_Tornado");
                if (locator != 0)
                {
                    m_pSplashParticles->m_pLocator = locator;
                }
                m_pSplashParticles->vf29(true);
                m_pSplashParticles->vf30(true);
                m_pSplashParticles->m_unkBC = 0.8f;
                m_pSplashParticles->m_unk4C = 0.268835f;
                m_pSplashParticles->vf20(1, 3.7197537f);
                m_pSplashParticles->vf22(Toshi::TVector4(1.0f, 1.0f, 1.0f, 1.0f));
                m_pSplashParticles->vf24(Toshi::TVector4(1.0f, 1.0f, 1.0f, 0.0f));
                m_pSplashParticles->m_unkDC = Toshi::TVector3::VEC_NEGY;
                m_pSplashParticles->vf28(2, 1);
                m_pSplashParticles->vf11(s_fSplashMinimum, s_fSplashMaximum);
                m_pSplashParticles->SetNumParticles(60);
            }
        }
    }
    else
    {
        m_unk2B4 = 0.0f;
        if (m_pSplashParticles != 0)
        {
            m_pSplashParticles->vf29(false);
            m_pSplashParticles->vf30(false);
            m_pSplashParticles->vf20(0, 0.0f);
            m_pSplashParticles->SetNumParticles(m_pSplashParticles->GetNumParticles());
            m_pSplashParticles = 0;
        }
    }

    // The units that go around the tornado: after some time each of them is thrown out
    for (int i = 0; i < NUM_LAYERS; i++)
    {
        for (Toshi::TNodeList<AUnitNode>::Iterator it = m_aLayers[i].Begin(); it != m_aLayers[i].End();)
        {
            AUnitNode* node = it.Get();
            ++it;
            if (node->m_oUnit == 0 || node->m_oUnit->m_pUnit == 0)
            {
                m_oFreeNodes.InsertHead(m_aLayers[i].Remove(node));
            }
            else if (node->m_unk0C >= node->m_unk10)
            {
                InitUnitForFling(*node, false);
                m_oFlungUnits.InsertHead(m_aLayers[i].Remove(node));
            }
            else
            {
                node->f10027f20(position, deltaTime);
            }
        }
    }

    // The units that were thrown out: those that come down inside the park stay there, dead
    for (Toshi::TNodeList<AUnitNode>::Iterator flung = m_oFlungUnits.Begin(); flung != m_oFlungUnits.End();)
    {
        AUnitNode* node = flung.Get();
        ++flung;
        AActiveUnit* unit = node->m_oUnit != 0 ? static_cast<AActiveUnit*>(node->m_oUnit->m_pUnit) : 0;
        if (unit == 0 || (unit->m_unk14 & AUnit::UNITFLAG_DYING))
        {
            m_oFreeNodes.InsertHead(m_oFlungUnits.Remove(node));
        }
        else if (!node->f100281c0(position, deltaTime))
        {
            Toshi::TVector3 unitPosition = unit->m_pSteer->GetPosition();
            f10028880(unitPosition);
            unit->m_pSteer->SetPosition(unitPosition);
            ASimJPTerrain* terrain = AParkManager::GetSimJPTerrain();
            unit->HurtUnit(DAMAGE_INFINITE, static_cast<AUnit::UnitHurtType>(9), this);
            if (unitPosition.x < 10.0f || unitPosition.z < 10.0f || unitPosition.x > (float)(terrain->GetHeightField()->GetFieldSizeX() - 10) ||
                unitPosition.z > (float)(terrain->GetHeightField()->GetFieldSizeZ() - 10))
            {
                AParkManager::GetParkInfo()->HaveHadTornadoFatality();
                unit->UnitExitPark();
                node->m_oUnit = 0;
            }
            else
            {
                AAnimatableObject* object = unit->GetAnimatableObject();
                Toshi::TVector3 facing = object->GetModel()->m_unk20;
                facing.y = 0.0f;
                facing.Normalise();
                object->GetModel()->m_unk20 = facing;
                object->SetUpdateModel(true);
                unit->SetControl(true);
                unit->SetHashing(true);
                unit->SetHashExclude(true);
                if (unit->m_unk14 & AUnit::UNITFLAG_ACTIVEUNIT)
                {
                    facing.RotateY(-Toshi::TMath::HALF_PI);
                    object->SetFacingDirect(facing);
                }
                else if ((unit->m_unk14 & AUnit::UNITFLAG_VISITOR) && !node->m_unk59)
                {
                    object->StopAllUserAnimations(false);
                    object->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(22), "bk", AAnimationRef::DEFAULT_ANIM_WEIGHT, 1.0f, 1.0f, false,
                                             AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION,
                                             AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START,
                                             AAnimationRef::DEFAULT_ANIM_END);
                    object->SetLockLastPose(static_cast<OBJECT_ANIM_STATES>(22), "bk", true);
                }
            }
            if (unit->m_unk14 & AUnit::UNITFLAG_ACTIVEUNIT)
            {
                unit->SetDisplayPanic(false);
            }
            m_oFreeNodes.InsertHead(m_oFlungUnits.Remove(node));
        }
    }

    AActiveUnit::Imp_UpdateControl(deltaTime);
}
