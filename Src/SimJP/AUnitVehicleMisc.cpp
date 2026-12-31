// AUnitVehicle: wheels.
#include "AUnitVehicle.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGameController.h"
#include "AParticleSystem.h"
#include "AUnitManager.h"
#include "AParticles.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ASteer.h"
#include "ATreeManager.h"

extern AApplication g_oTheApp;

AVisibleUnit* AUnitVehicle::LoadWheel(Toshi::TVector3& position)
{
    return static_cast<AVisibleUnit*>(AUnitManager::GetUnitManager()->CreateUnit("wheel", position, Toshi::TVector3::VEC_POSX));
}

void AUnitVehicle::SoundState_StartEngine()
{
    if (m_iEngineState == 0)
    {
        PlaySound_EngineStart();
    }
}

AUnitVehicle::AUnitVehicle()
    : m_ucVehicleFlags(0),
      m_fStateDuration(0.0f),
      m_cJeepState(0),
      m_fSmokeIntensity(0.0f),
      m_fFireIntensity(0.0f),
      m_fSkinTransition(0.0f),
      m_fUnk98(0.0f),
      m_fHealth(100.0f),
      m_bUserControlAllowed(true),
      m_fWheelTurn(0.0f),
      m_unkD8(2),
      m_unkDC(2),
      m_unkE0(2),
      m_unkE4(2),
      m_iDoorSignal(3),
      m_unkF8(0.0f),
      m_unkFC(0.0f),
      m_pParticles(0),
      m_fBatteryLife(300.0f),
      m_pOwnerComponent(0),
      m_fTimeSinceHorn(m_fMinHornBeepDelta),
      m_fHornInterval(m_fMinHornBeepDelta),
      m_iEngineState(0),
      m_iEngineRunningSound(-1),
      m_unk130(0.0f),
      m_unk134(false),
      m_bTRexAttack(false),
      m_unk136(0),
      m_fMinMailSpamTime(0.0f),
      m_unk140(0.0f),
      m_unk194(0.0f),
      m_unk198(0.0f),
      m_unk19C(0.0f)
{
    m_apWheels[0] = 0;
    m_apWheels[1] = 0;
    m_apWheels[2] = 0;
    m_apWheels[3] = 0;
    m_apWheelParticles[0] = 0;
    m_apWheelParticles[1] = 0;
    m_apWheelParticles[2] = 0;
    m_apWheelParticles[3] = 0;
    m_pSmokeSplash = 0;
    m_pFireParticles = 0;
    m_pSmokeParticles = 0;
}

AUnitVehicle::~AUnitVehicle()
{
    m_apWheels[0]->UnitExitPark();
    m_apWheels[1]->UnitExitPark();
    m_apWheels[2]->UnitExitPark();
    m_apWheels[3]->UnitExitPark();
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    if (m_pFireParticles)
    {
        particleSystem->StopParticles(m_pFireParticles);
        m_pFireParticles = 0;
    }
}

// The trees move when the vehicle drives through them
void AUnitVehicle::CheckForTrees()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TVector3 position(GetSteer().GetPosition());
    unsigned int x = static_cast<unsigned int>(position.x);
    unsigned int z = static_cast<unsigned int>(position.z);
    if (terrain->IsTree(x, z))
    {
        AParkManager::GetTreeManager()->ApplyAnimation(x, z, static_cast<ATreeManager::TREEANIMATIONTYPE>(3), 0.3f, GetSteer().GetPosition(),
                                                       GetSteer().GetFacingDir(), 1.5f);
    }
}
