// AMiniGameState: switching the scope, which calls IsScopeZoomedIn of AMiniGameState.cpp out of line.
#include "AMiniGameState.h"
#include "TMath.h"
#include "AApplication.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "TScheduler.h"
#include "AScopeCamera.h"

extern AApplication g_oTheApp;

void AMiniGameState::ScopeZoomToggle()
{
    if (IsScopeZoomedIn())
    {
        SetScopeZoomLevel(0.0f, true, false);
        return;
    }
    SetScopeZoomLevel(1.0f, true, false);
}

void AMiniGameState::DoScopeCameraZoom(float amount, AScopeCamera& camera)
{
    float deltaTime = g_oTheApp.GetKernel()->GetScheduler()->GetCurrentTimeDelta();
    float previousLevel = GetScopeZoomLevel();
    float level = GetScopeZoomLevel() + 0.6f * amount * deltaTime;
    Toshi::TMath::Clip(level, 0.0f, 1.0f);
    SetScopeZoomLevel(level, false, true);
}

// Fills the magazine from the spare bullets; a negative number of spare bullets never runs out
void AMiniGameState::ReloadWeapon()
{
    int bullets = m_aiBulletsPerMag[m_eWeapon] - m_aiBulletsLeftInMag[m_eWeapon];
    if (!m_abBulletLoaded[m_eWeapon])
    {
        bullets++;
    }
    if (m_aiExtraBulletsLeft[m_eWeapon] >= 0)
    {
        bullets = Toshi::TMath::Min(bullets, m_aiExtraBulletsLeft[m_eWeapon]);
    }
    if (bullets > 0)
    {
        if (m_aiExtraBulletsLeft[m_eWeapon] > 0)
        {
            m_aiExtraBulletsLeft[m_eWeapon] -= bullets;
        }
        if (m_abBulletLoaded[m_eWeapon])
        {
            m_aiBulletsLeftInMag[m_eWeapon] += bullets;
        }
        else
        {
            m_aiBulletsLeftInMag[m_eWeapon] += bullets - 1;
            m_abBulletLoaded[m_eWeapon] = true;
            ASoundManager* sounds = g_oTheApp.GetRootTask()->GetSoundSystem();
            sounds->PlaySound(AShootingUnitComponent::GetLoadRoundSound(m_eWeapon), 0, 1.0f);
        }
        float reloadWait = AShootingUnitComponent::GetWeaponConstant(m_eWeapon, AShootingUnitComponent::s_caReloadWait);
        SetWaitToShoot(reloadWait);
        m_fReloadEndTime = AParkManager::GetParkTime()->GetTotalParkTime() + reloadWait;
        m_fReloadStartTime = AParkManager::GetParkTime()->GetTotalParkTime();
    }
}

bool AMiniGameState::ShootWeapon()
{
    bool fired;
    ASound::SFXID sound;
    if (m_abBulletLoaded[m_eWeapon])
    {
        AUnit* unit = GetShootAimUnit();
        UnitShotPosition shotPosition = static_cast<UnitShotPosition>(0);
        if (unit)
        {
            if (CanShootUnit(unit))
            {
                Toshi::TVector3 position;
                shotPosition = GetShotInfo(position);
                if (ShotTarget(unit, position, shotPosition))
                {
                    CountHit();
                }
                else
                {
                    CountMiss();
                }
            }
            else
            {
                CountMiss();
            }
        }
        else
        {
            CountMiss();
        }
        PlayShootingVoiceOver(unit, shotPosition);
        m_abBulletLoaded[m_eWeapon] = false;
        sound = AShootingUnitComponent::GetFireRoundSound(m_eWeapon);
        AScopeCamera* camera = GetScopeCamera();
        if (camera)
        {
            camera->Recoil(AShootingUnitComponent::GetWeaponConstant(m_eWeapon, AShootingUnitComponent::s_caRecoilMagnitude),
                           AShootingUnitComponent::GetWeaponConstant(m_eWeapon, AShootingUnitComponent::s_caRecoilTime));
        }
        m_fRecoilStartTime = AParkManager::GetParkTime()->GetTotalParkTime();
        m_fRecoilEndTime = m_fRecoilStartTime + AShootingUnitComponent::GetWeaponConstant(m_eWeapon, AShootingUnitComponent::s_caRecoilTime);
        fired = true;
    }
    else
    {
        sound = AShootingUnitComponent::GetEmptyChamberSound(m_eWeapon);
        fired = false;
    }
    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(sound, 0, 1.0f);
    return fired;
}
