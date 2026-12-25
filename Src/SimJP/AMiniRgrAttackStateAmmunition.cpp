// AMiniRgrAttackState: the ammunition that the helicopter carries, and the enabled modes.
#include "AMiniRgrAttackState.h"
#include "AUnitHelicopterCommon.h"

void AMiniRgrAttackState::LoadNextRound()
{
    AMiniGameState::LoadNextRound();
    AUnitHelicopterCommon::ItemType item = GetItemType(m_eMode);
    if (item > 0 && item < 7 && m_aiExtraBulletsLeft[m_eWeapon] != -1)
    {
        AUnitHelicopterCommon* helicopter = static_cast<AUnitHelicopterCommon*>(GetOwner());
        int numBullets = m_aiExtraBulletsLeft[m_eWeapon];
        numBullets += m_abBulletLoaded[m_eWeapon] ? 1 : 0;
        helicopter->SetItemCount(item, numBullets);
    }
}

void AMiniRgrAttackState::ReloadWeapon()
{
    AMiniGameState::ReloadWeapon();
    AUnitHelicopterCommon::ItemType item = GetItemType(m_eMode);
    if (item > 0 && item < 7 && m_aiExtraBulletsLeft[m_eWeapon] != -1)
    {
        AUnitHelicopterCommon* helicopter = static_cast<AUnitHelicopterCommon*>(GetOwner());
        int numBullets = m_aiExtraBulletsLeft[m_eWeapon];
        numBullets += m_abBulletLoaded[m_eWeapon] ? 1 : 0;
        helicopter->SetItemCount(item, numBullets);
    }
}
