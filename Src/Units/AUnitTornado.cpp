// The tornado and visitor dialog class functions.
#include "UnitsClasses.h"

const float AUnitTornado::s_fSplashMinimum = 1.0f;
const float AUnitTornado::s_fSplashMaximum = 5.0f;

AUnitTornado::AUnitTornado()
    : m_unk270(Toshi::TVector3::VEC_POSZ)
{
    m_unk288 = Toshi::TVector3::VEC_POSZ;
    m_unk294 = 3.0f;
    m_unk298 = 5.0f;
    m_unk2A4 = false;
    m_unk2B8 = false;
    m_pParticles = 0;
    m_pSplashParticles = 0;
    m_unk29C = 0.0f;
    m_pSplashSetting = g_oTheApp.GetRootTask()->GetParticleSystem()->GetAnimParticleLibrary()->GetSetting("Large_Splash");
    m_unk2B4 = 0;

    // the nodes that hold the units the tornado picks up
    for (int i = 0; i < NUM_NODES; i++)
    {
        m_oFreeNodes.InsertHead(new AUnitNode);
    }
}

AUnitTornado::~AUnitTornado()
{
    m_oFlungUnits.DeleteAll();
    m_oFreeNodes.DeleteAll();
    for (int i = 0; i < NUM_LAYERS; i++)
    {
        m_aLayers[i].DeleteAll();
    }

    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    if (m_pParticles != 0 && !m_pParticles->m_unkB4)
    {
        particleSystem->StopParticles(m_pParticles);
    }
}

// Any hurt ends the tornado: its particles die down and every unit it holds is thrown out.
void AUnitTornado::HurtUnit(float, AUnit::UnitHurtType, AUnit*)
{
    if (m_pParticles != 0)
    {
        m_pParticles->m_unkA4 = 10.0f;
        m_pParticles->m_unkAC = 1;
        m_pAnimatableObject->StopAllUserAnimations(false);
        m_pParticles = 0;
    }
    m_unk2B8 = true;
    // the original reads the position here and does not use it
    m_pSteer->GetPosition();

    for (int i = 0; i < NUM_LAYERS; i++)
    {
        for (Toshi::TNodeList<AUnitNode>::Iterator it = m_aLayers[i].Begin(); it != m_aLayers[i].End();)
        {
            AUnitNode* node = it.Get();
            ++it;
            InitUnitForFling(*node, false);
            m_oFlungUnits.InsertHead(m_aLayers[i].Remove(node));
        }
    }
}

// The tornado starts its particles and picks one building at random as its target.
bool AUnitTornado::OnCreate()
{
    AActiveUnit::OnCreate();
    m_unk29C = 0.0f;
    m_pParticles = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->CreateTornadoParticles(this);
    if (m_pParticles != 0)
    {
        m_pParticles->m_unkA4 = 10.0f;
        m_pParticles->m_unkAC = 0;
    }

    Toshi::TNodeList<AUnit>& units = AUnitManager::GetSingleton()->GetUnitList();
    int numBuildings = 0;
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != units.End(); ++it)
    {
        if (!(it->m_unk14 & AUnit::UNITFLAG_DYING) && (it->m_unk14 & AUnit::UNITFLAG_BUILDING))
        {
            numBuildings++;
        }
    }

    int target = g_oTheApp.GetRootTask()->GetRandom().GetInt(numBuildings);
    int index = 0;
    for (Toshi::TNodeList<AUnit>::Iterator building = units.Begin(); building != units.End(); ++building)
    {
        if (!(building->m_unk14 & AUnit::UNITFLAG_DYING) && (building->m_unk14 & AUnit::UNITFLAG_BUILDING))
        {
            if (index == target)
            {
                m_oTarget = building->m_oProxy;
                break;
            }
            index++;
        }
    }

    m_unk2A4 = false;
    return true;
}

void AUnitTornado::OnDestroy()
{
    AParkManager::GetParkInfo()->HaveHadTornado();
    AActiveUnit::OnDestroy();
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    if (m_pParticles != 0)
    {
        particleSystem->StopParticles(m_pParticles);
        m_pParticles = 0;
    }
}

bool AUnitTornado::Imp_UpdateMovement(float deltaTime)
{
    AVisibleUnit::Imp_UpdateMovement(deltaTime);
    return true;
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitTornado)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitVisitorDialog)

void AUnitTornado::Imp_UpdateAesthetics(float deltaTime)
{
    Toshi::TCString name("t_loop");
    OBJECT_ANIM_STATES state = AAnimatableObjectType::FindState(name);
    m_pAnimatableObject->PlayAnimExplicit(state, name, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, -1.0f,
        AAnimationRef::DEFAULT_NOTIFY_MODE, AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION,
        AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    AActiveUnit::Imp_UpdateAesthetics(deltaTime);
}

// Moves the last unit of a layer to the layer above, making room there first; a unit
// that leaves the top layer is thrown out of the tornado.
void AUnitTornado::MoveUnitsInLayerUp(unsigned int layer)
{
    if (layer == NUM_LAYERS - 1)
    {
        InitUnitForFling(*m_aLayers[layer].Tail(), true);
        m_oFlungUnits.InsertHead(m_aLayers[layer].RemoveTail());
        return;
    }

    if (m_aLayers[layer + 1].Count() >= 4)
    {
        MoveUnitsInLayerUp(layer + 1);
    }
    m_aLayers[layer].Tail()->m_unk58 = true;
    m_aLayers[layer + 1].InsertHead(m_aLayers[layer].RemoveTail());
}
