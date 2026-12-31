// AMission: script functions that open a dialog, show a hint or read the state of the game.
#include "AParams.h"
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AMission.h"
#include "AMissionFSM.h"
#include "APhotoAlbum.h"
#include "AMissionController.h"
#include "AVisBalloonComponent.h"
#include "APhotoAlbum.h"
#include "AParkManager.h"
#include "AParkTime.h"
#include "ATriggerManager.h"
#include "ATrigger.h"
#include "AParkInfo.h"
#include "AStateClasses.h"
#include "AGUISystem.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "AParkEventSystem.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AFossilHuntManager.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundSet.h"
#include "ACheatActivator.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "ALocale.h"
#include "AModalDialogState.h"
#include "AOptions.h"
#include "APhotoAnalyser.h"
#include "AParkStatistics.h"
#include "AFeatureInfo.h"
#include "AMusterTrigger.h"
#include "AResearchItem.h"
#include "ADialogClasses.h"
#include "AToolbarHudElement.h"
#include "AGUIMenuItem.h"
#include "PGUIMenuBar.h"
#include "AUnitBuilding.h"
#include "AUnitDinosaur.h"
#include "AUnitStaff.h"
#include "AVisitorInterface.h"
#include "AHatcheryComponent.h"
#include "AAvoidBeaconComponent.h"
#include "ADinoLureComponent.h"
#include "AVisSafariComponent.h"
#include "AVisRideComponent.h"
#include "AUnitSelection.h"
#include "ADefaultState.h"
#include "AUnitInfoState.h"
#include "ASoundManager.h"
#include "TSystem.h"
#include "PPropertyValue.h"
#include "ASaveData.h"
#include "ASelectState.h"

extern AApplication g_oApplication;

bool AMission::Deserialise(ASaveData& data)
{
    Toshi::TPCString stateName;
    m_pState = 0;
    data.GetValue("MissionState", stateName);
    for (Toshi::TNodeList<AMissionFSMState>::Iterator it = m_pFSM->m_oStates.Begin();
         it != Toshi::TNodeList<AMissionFSMState>::Iterator(m_pFSM->m_oStates.End()); ++it)
    {
        if (stateName == it->m_sName)
        {
            m_pState = it.Get();
            break;
        }
    }
    data.GetValue("MissionFlags", m_uiFlags);
    if (data.GetClassVersionMajor(m_sClass) >= 2)
    {
        bool resumed;
        data.GetValue("Resumed", resumed);
        int numTimers;
        data.GetValue("NumTimers", numTimers);
        data.GetValue("TimerArray", m_afTimers, numTimers);
        data.GetValue("MissionTimer", m_fMissionTimer);
        data.GetValue("EndReason", m_iEndReason);
        data.GetValue("CurrentMiniGameParamList", m_iCurrentMiniGameParamList);
        AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_pRadarTarget);
        data.GetValue("HasRadarDestTarget", m_bHasRadarDestTarget);
        AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_pMiniGameUnit);
    }
    m_oVars.Deserialise(data);
    if (data.GetClassVersionMajor(m_sClass) >= 3)
    {
        data.GetValue("EnabledHints", m_uiHintFlags);
        data.GetValue("HintVisible", m_bHintShown);
    }
    return true;
}

// The first parameter names the event; up to three more are its values.
AParam AMission::SendMail(const AParams& params, AParams&)
{
    AParkEventSystem* eventSystem = AParkManager::GetParkEventSystem();
    int type = eventSystem->EventNameToId(Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString()));
    if (params.NumParams() > 1)
    {
        PPropertyValue value1;
        ParamToPropertyValue(params.GetParam(1), value1);
        if (params.NumParams() > 2)
        {
            PPropertyValue value2;
            ParamToPropertyValue(params.GetParam(2), value2);
            if (params.NumParams() > 3)
            {
                PPropertyValue value3;
                ParamToPropertyValue(params.GetParam(3), value3);
                eventSystem->AddEvent(type, value1, value2, value3, false, 0, 0.0f);
            }
            else
            {
                eventSystem->AddEvent(type, value1, value2, false, 0, 0.0f);
            }
        }
        else
        {
            eventSystem->AddEvent(type, value1, false, 0, 0.0f);
        }
    }
    else
    {
        eventSystem->AddEvent(type, false, 0, 0.0f);
    }
    return AParam(true);
}

// Returns true once the player has closed the dialog; until then the script calls this again.
AParam AMission::ShowPhotoAnalyserDialog(const AParams&, AParams&)
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AModalDialogState::m_sClass) || state.IsA(AUnitInfoState::m_sClass))
    {
        return AParam(false);
    }
    if (m_uiFlags & 1)
    {
        return AParam(false);
    }
    if (m_uiFlags & 2)
    {
        m_uiFlags &= ~2;
        return AParam(true);
    }
    AModalDialogState* dialogState = new AModalDialogState(&APhotoAnalyserDialog::m_sClass);
    AGameDialog* dialog = dialogState->m_pDialog;
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(dialogState);
    m_oGameDialogListener.Connect(&dialog->m_oDialogEmitter, this, OnCloseGameDialog, 0);
    dialogState->GetHUDState().SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                  static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    m_uiFlags |= 1;
    return AParam(false);
}

AParam AMission::ShowPhotoAlbumDialog(const AParams&, AParams&)
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AModalDialogState::m_sClass) == true || state.IsA(AUnitInfoState::m_sClass) == true)
    {
        return AParam(false);
    }
    if (m_uiFlags & 1)
    {
        return AParam(false);
    }
    if (m_uiFlags & 2)
    {
        m_uiFlags &= ~2;
        return AParam(true);
    }
    AParkManager::GetPhotoAlbum()->CacheAllPhotosTextures();
    AModalDialogState* dialogState = new AModalDialogState(&APhotoAlbumDialog::m_sClass);
    if (AParkManager::GetPhotoAlbum()->IsPhotoAlbumDialogEnabled() != true)
    {
        return AParam(true);
    }
    APhotoAlbumDialog* dialog = static_cast<APhotoAlbumDialog*>(dialogState->m_pDialog);
    dialog->AttachPhotoAlbum(AParkManager::GetPhotoAlbum());
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(dialogState);
    m_oGameDialogListener.Connect(&dialog->m_oDialogEmitter, this, OnCloseGameDialog, 0);
    m_uiFlags |= 1;
    return AParam(false);
}

// The heading, and a message made of two texts.
AParam AMission::ShowMessageConcat(const AParams& params, AParams&)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TLString message = locale->GetTemporary(Toshi::TWString().Format(
        L"%s %s", Toshi::TSystem::GetLocale()->Get(params.GetParam(1).GetString())->GetString(0),
        Toshi::TSystem::GetLocale()->Get(params.GetParam(2).GetString())->GetString(0)));
    return AParam(DisplayDialog(Toshi::TSystem::GetLocale()->Get(params.GetParam(0).GetString()), message));
}

// The first parameter is the class of the state, the second the class of the dialog that it shows.
AParam AMission::IsCurrentGameState(const AParams& params, AParams&)
{
    const Toshi::TCString& stateName = params.GetParam(0).GetString();
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsExactly(*Toshi::TClass::Find(stateName.GetString(0), 0)) == true)
    {
        if (params.NumParams() > 1)
        {
            const Toshi::TCString& dialogName = params.GetParam(1).GetString();
            if (state.IsA(AModalDialogState::m_sClass))
            {
                AGameDialog* dialog = static_cast<AModalDialogState&>(state).m_pDialog;
                if (dialog->IsA(*Toshi::TClass::Find(dialogName.GetString(0), 0)) == true)
                {
                    return AParam(true);
                }
            }
            else if (state.IsA(AUnitInfoState::m_sClass))
            {
                AUnitDialog* dialog = static_cast<AUnitInfoState&>(state).GetActiveDialog();
                if (dialog->IsA(*Toshi::TClass::Find(dialogName.GetString(0), 0)) == true)
                {
                    return AParam(true);
                }
            }
        }
        else
        {
            return AParam(true);
        }
    }
    return AParam(false);
}

// Whether a fossil of the species is in the store.
AParam AMission::FossilsFound(const AParams& params, AParams&)
{
    bool found = false;
    ADNAManager* dnaManager = AParkManager::GetDNAManager();
    Toshi::TPCString species = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    Toshi::TNodeList<ADNAItem>& items = dnaManager->GetItemsStored();
    for (Toshi::TNodeList<ADNAItem>::Iterator it = items.Begin(); it != Toshi::TNodeList<ADNAItem>::Iterator(items.End()); ++it)
    {
        if (it->m_eType == 0 && dnaManager->GetDinoList()->GetDinoInfo(it->m_iDinoIndex)->m_oTypeName.Compare(species) == 0)
        {
            found = true;
        }
    }
    return AParam(found);
}

// Selects the first unit of a type.
AParam AMission::SelectUnit(const AParams& params, AParams&)
{
    Toshi::TPCString typeName = Toshi::TSystem::GetCStringPool()->Get(params.GetParam(0).GetString());
    Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (!it->IsDying() && typeName.Compare(it->GetTypeInfo()->m_oTypeName) == 0)
        {
            Toshi::TManagedPtr<AUnitProxy> unit = it->m_oProxy;
            ARootState& state = ARootStateController::GetRootStateController()->GetCurrentGameState();
            state.TransferControl(new ASelectState(unit));
            return AParam(true);
        }
    }
    return AParam(false);
}

// The number of eggs of a species that a hatchery is working on.
AParam AMission::CurrentHatching(const AParams& params, AParams&)
{
    int numEggs = 0;
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString species = pool->Get(params.GetParam(0).GetString());
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    Toshi::TPCString hatcheryName = pool->Get("hatchery");
    Toshi::TNodeList<AUnit>& units = unitManager->GetUnitList();
    for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
    {
        if (it->IsBuilding() == true && !it->IsDying() && hatcheryName == it->GetTypeInfo()->m_oTypeName)
        {
            const AHatcheryComponent* hatchery =
                static_cast<const AHatcheryComponent*>(static_cast<const AVisibleUnit*>(it.Get())->GetComponent(AHatcheryComponent::m_sClass));
            if (hatchery != 0)
            {
                ADNAManager* dnaManager = AParkManager::GetDNAManager();
                int dinoType = hatchery->m_iCurrentDinoType;
                if (dinoType >= 0 && dnaManager->GetDinoList()->GetDinoInfo(dinoType)->m_oTypeName.Compare(species) == 0)
                {
                    numEggs = hatchery->m_iNumberDemanded;
                    if (numEggs > 0)
                    {
                        break;
                    }
                }
            }
        }
    }
    return AParam(numEggs);
}

// The ID of the first visitor of a special type, or 0.
AParam AMission::FindSpecialVisitor(const AParams&, AParams&)
{
    unsigned int uid = 0;
    Toshi::TManagedPtr<AUnitProxy> proxy;
    Toshi::TNodeList<AUnitProxyNode>& visitors = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_VISITORS);
    for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = visitors.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(visitors.End()); ++it)
    {
        proxy = it->m_oProxy;
        AVisitorInterface* visitor = static_cast<AVisitorInterface*>(AUnit::GetUnitFromProxy(proxy));
        if (visitor != 0 && (visitor->GetVisitorTypeInfo().m_ucFlags & 4))
        {
            uid = visitor->GetUID();
            break;
        }
    }
    return AParam(static_cast<int>(uid));
}

// Returns true once the player has closed the popup; until then the script calls this again.
bool AMission::DisplayDialog(const Toshi::TLString& heading, Toshi::TLString message)
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AModalDialogState::m_sClass) || state.IsA(AUnitInfoState::m_sClass))
    {
        return false;
    }
    if (m_uiFlags & 1)
    {
        return false;
    }
    if (m_uiFlags & 2)
    {
        m_uiFlags &= ~2;
        return true;
    }
    AMessagePopupState* popup = new AMessagePopupState(heading, message, false,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       false, 60.0f);
    m_oHelpInfoListener.Connect(&popup->m_oResponseEmitter, this, OnHelpInfo, 0);
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    popup->GetHUDState().SetHUD(static_cast<AGUIGameHUD::HUDComponents>(popup->GetHUDState().GetHUD() & ~0xC00));
    m_uiFlags |= 1;
    return false;
}

// The face dialog of a mission: an intro, a result or a message from one of the park's characters. Like
// DisplayDialog, it returns true once the player has closed it.
bool AMission::DisplayFaceDialog(const Toshi::TLString& heading, Toshi::TLString message, const Toshi::TCString& face, eMissionDialog type)
{
    if (AMissionController::GetInstance()->IsPaused())
    {
        return false;
    }
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AModalDialogState::m_sClass) || state.IsA(AUnitInfoState::m_sClass))
    {
        return false;
    }
    if (m_uiFlags & 1)
    {
        return false;
    }
    if (m_uiFlags & 2)
    {
        m_uiFlags &= ~2;
        return true;
    }
    Toshi::TSystem::GetLocale();
    AGUICommands::eSimJPCommandEnum command1 = static_cast<AGUICommands::eSimJPCommandEnum>(3);
    AGUICommands::eSimJPCommandEnum command2 = static_cast<AGUICommands::eSimJPCommandEnum>(0);
    // A failure offers two other buttons than the usual OK.
    if (type == 4)
    {
        ASoundManager::GetInstance()->StopAllSounds();
        PlayFailureVO();
        command1 = static_cast<AGUICommands::eSimJPCommandEnum>(0x14);
        command2 = static_cast<AGUICommands::eSimJPCommandEnum>(0x15);
    }
    else if (type == MISSIONDIALOG_VICTORY)
    {
        ASoundManager::GetInstance()->StopAllSounds();
        PlayVictoryVO();
    }
    else if (type == MISSIONDIALOG_INTRO)
    {
        PlayIntroVO();
    }
    AMessagePopupState* popup = new AMessagePopupState(heading, message, false, &ATutorialPopup::m_sClass, command1, command2,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       false, 60.0f);
    ATutorialPopup* tutorial = static_cast<ATutorialPopup*>(popup->GetDialog());
    Toshi::TPCString firstIcon;
    Toshi::TPCString secondIcon;
    Toshi::TPCString thirdIcon;
    tutorial->SetHelperIcons(firstIcon, secondIcon, thirdIcon);
    if (type == MISSIONDIALOG_VICTORY)
    {
        tutorial->SetVictoryPanelEnabled(true, true);
    }
    else if (type == 4)
    {
        tutorial->SetVictoryPanelEnabled(true, false);
    }
    if (!face.IsEmpty())
    {
        tutorial->SetFace(face);
    }
    m_oHelpInfoListener.Connect(&popup->m_oResponseEmitter, this, OnHelpInfo, 0);
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    popup->GetHUDState().SetHUD(static_cast<AGUIGameHUD::HUDComponents>(popup->GetHUDState().GetHUD() & ~0xC00));
    m_uiFlags |= 1;
    return false;
}

// A hint is a text of its own or belongs to an objective: its name, its tip or its description.
void AMission::ShowHint(const HintInfo& hint)
{
    Toshi::TLString message;
    if (hint.m_iObjective < 0)
    {
        message = ALocale::FormatTags(hint.m_oText);
    }
    else
    {
        switch (hint.m_iTextType)
        {
        case 0:
            message = AMissionController::GetInstance()->GetObjectiveName(hint.m_iObjective);
            break;
        case 1:
            message = AMissionController::GetInstance()->GetObjectiveTip(hint.m_iObjective);
            break;
        case 2:
            message = AMissionController::GetInstance()->GetObjectiveDescription(hint.m_iObjective, 0);
            break;
        }
    }
    m_bHintShown = true;
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(message, 0.0f);
}

bool AMission::OnHelpInfo(AMission* mission, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    if (mission->m_uiFlags & 1)
    {
        mission->m_uiFlags = (mission->m_uiFlags & ~1) | 2;
    }
    state->RemoveSelf();
    if (event->m_eCommand == 0x14)
    {
        AMissionController::GetInstance()->RestartCurrentMission();
    }
    return false;
}

AParam AMission::ShowNextHint(const AParams&, AParams&)
{
    bool shown = false;
    if (!AMissionController::GetInstance()->IsPaused())
    {
        AGUISystem::GetGUISystem();
        Toshi::TSystem::GetLocale();
        Toshi::TArray<HintInfo>::Iterator last = m_itCurrentHint;
        Toshi::TArray<HintInfo>::Iterator begin = m_aHints.Begin();
        Toshi::TArray<HintInfo>::Iterator it = last.IsValid() ? last : begin;
        do
        {
            ++it;
            if (!it.IsValid())
            {
                it = begin;
            }
            if (!(m_uiHintFlags & it->m_iFlag))
            {
                ShowHint(*it);
                m_itCurrentHint = it;
                shown = true;
                break;
            }
        } while (it != last);
    }
    if (!shown)
    {
        g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
        m_bHintShown = false;
    }
    return AParam(true);
}

AParam AMission::SetMessageLocaleFormat(const AParams& params, AParams& result)
{
    if (AMissionController::GetInstance()->IsPaused())
    {
        return AParam(false);
    }
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AModalDialogState::m_sClass) || state.IsA(AUnitInfoState::m_sClass))
    {
        return AParam(false);
    }
    if (m_uiFlags & 1)
    {
        return AParam(false);
    }
    if (m_uiFlags & 2)
    {
        m_uiFlags &= ~2;
        return AParam(true);
    }
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TLString message;
    FormatMessageA(1, params, result, message);
    AMessagePopupState* popup = new AMessagePopupState(locale->Get(params.GetParam(0).GetString()), message, false,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       false, 60.0f);
    m_oHelpInfoListener.Connect(&popup->m_oResponseEmitter, this, OnHelpInfo, 0);
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    m_uiFlags |= 1;
    return AParam(false);
}
