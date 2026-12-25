// AArtifactPlacementState: the marker on the ground and the artifacts the rangers bring.
#include "AArtifactPlacementState.h"
#include "ATerrainSelection.h"
#include "ASimJPTerrain.h"
#include "AParkManager.h"
#include "AActualStaffControllerList.h"
#include "ADeployArtifactServiceTarget.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "TMemory.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool AArtifactPlacementState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (command == 3)
    {
        if (m_ucFlags & FLAG_VALIDPOSITION)
        {
            ProcessDeployCommand();
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(3);
            RemoveSelf();
        }
        else
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(11);
        }
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}

void AArtifactPlacementState::Render()
{
    if (!(m_ucFlags & FLAG_POSITIONCHANGED))
    {
        return;
    }
    RemovePositionDecal();
    if (m_ucFlags & FLAG_VALIDPOSITION)
    {
        Toshi::TVector3 colour = ATerrainSelection::sm_vValidCol;
        SetPositionDecal(m_oPosition, colour);
    }
    else
    {
        Toshi::TVector3 colour = ATerrainSelection::sm_vInvalidCol;
        SetPositionDecal(m_oPosition, colour);
    }
    m_ucFlags &= ~FLAG_POSITIONCHANGED;
}

void AArtifactPlacementState::OnActivate()
{
    AScrollingState::OnActivate();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    Toshi::TVector3 target;
    ACameraManager::GetCameraManager()->GetActiveCamera()->GetTargetPosition(target);
    m_oPosition.x = target.x;
    m_oPosition.y = target.z;
    if (IsPositionValid(m_oPosition))
    {
        Toshi::TVector3 colour = ATerrainSelection::sm_vValidCol;
        SetPositionDecal(m_oPosition, colour);
        m_ucFlags |= FLAG_VALIDPOSITION;
    }
    else
    {
        Toshi::TVector3 colour = ATerrainSelection::sm_vInvalidCol;
        SetPositionDecal(m_oPosition, colour);
        m_ucFlags &= ~FLAG_VALIDPOSITION;
    }
}

void AArtifactPlacementState::ProcessDeployCommand()
{
    switch (m_unk60)
    {
    case 0:
        DeployArtifact_HerbivoreLure(m_oPosition);
        break;
    case 1:
        DeployArtifact_CarnivoreLure(m_oPosition);
        break;
    case 2:
        DeployArtifact_DinoChewToy(m_oPosition);
        break;
    case 3:
        DeployArtifact_DinoFunBall(m_oPosition);
        break;
    }
}

void AArtifactPlacementState::DeployArtifact_HerbivoreLure(const Toshi::TVector2& position)
{
    Toshi::TVector3 targetPosition(position.x, 0.0f, position.y);
    ADeployArtifactServiceTarget* target = new ADeployArtifactServiceTarget(targetPosition, 0);
    AParkManager::GetParkManager()->GetRangerControllerList()->AddServiceTarget(target);
}

void AArtifactPlacementState::RemovePositionDecal()
{
    AParkManager::GetTerrain()->DestroyDecal(m_pPositionDecal);
}
