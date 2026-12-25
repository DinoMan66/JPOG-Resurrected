// ASafariLayingState: the state in which the player lays the safari route.
#include "AWallManager.h"
#include "APositionArrow.h"
#include "ASafariLayingState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASafariLayingState)

void ASafariLayingState::RemoveFlag(unsigned char flag)
{
    m_ucFlags &= ~flag;
}

void ASafariLayingState::SetFlag(unsigned char flag)
{
    m_ucFlags |= flag;
}

void ASafariLayingState::AllocateDecals()
{
}

AWallUnitNode* ASafariLayingState::GetWall(unsigned int x, unsigned int y)
{
    return g_8500a8->GetWall(x, y, (eWallDirEnum)0, true);
}

void ASafariLayingState::Render()
{
    RenderGarageEntryHelper();
    ARootState::Render();
}

// The arrow over the garage changes its colour while the path ends there
void ASafariLayingState::RenderGarageEntryHelper()
{
    if (m_pArrow->IsVisible() != true)
    {
        return;
    }
    if (m_oEnd.IsEqual(m_oGarageEntry) && IsFlag(1) == true && !m_unk1B4)
    {
        m_pArrow->SetSceneGraphGroup(static_cast<AGameController::SCENEGRAPHMODELGROUPS>(3));
        m_unk1B4 = true;
    }
    else if (!m_oEnd.IsEqual(m_oGarageEntry) && m_unk1B4 == true)
    {
        m_pArrow->SetSceneGraphGroup(static_cast<AGameController::SCENEGRAPHMODELGROUPS>(4));
        m_unk1B4 = false;
    }
    m_pArrow->Render();
}
