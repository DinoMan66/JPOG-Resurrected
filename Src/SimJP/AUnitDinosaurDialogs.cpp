// AUnitDinosaur: the dialogs of the retire and vaccinate orders, which the original calls out of line, and what the
// dinosaur's dialog shows.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AUnitDinosaur.h"
#include "ABehavoirSimLOD.h"
#include "AApplication.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AStateClasses.h"
#include "AUnitInfoState.h"
#include "AUnitVaccinationOrderPopup.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;
extern const unsigned int g_d0e564[];       // the text IDs of the diseases

// The state of the vaccination order's popup. The class is not named anywhere: name guess.
class AVaccinationInfoState : public AUnitInfoState
{
public:
    AVaccinationInfoState(Toshi::TManagedPtr<AUnitProxy> unit) : AUnitInfoState(unit, &AUnitVaccinationOrderPopup::m_sClass) {}

protected:
    virtual void UpdateSelection();
};

void AUnitDinosaur::ShowVaccinationDialog()
{
    AVaccinationInfoState* state = new AVaccinationInfoState(m_oProxy);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(state);
}

void AUnitDinosaur::ShowRetireDialog()
{
    AMessagePopupState* popup = new AMessagePopupState(Toshi::TSystem::GetLocale()->Get(0x100A), Toshi::TSystem::GetLocale()->Get(0x1439), false,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       false, 60.0f);
    m_unk2C8.Connect(&popup->m_oResponseEmitter, this, OnRetireConfirmMsgBoxHandler, 0);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
}

// The species and the number of the dinosaur.
void AUnitDinosaur::GetUserNameA(PPropertyValue& value)
{
    Toshi::TSystem::GetWStringPool();
    const Toshi::TWString& speciesName = *AParkManager::GetDNAManager()->GetDinoList()->GetDinoInfo(m_iDinoIndex)->GetScreenName();
    unsigned int identifier = GetUnitCountIdentifier();
    Toshi::TWString text;
    text.Format(L"%s #%i", speciesName.GetString(0), identifier);
    value = Toshi::TSystem::GetWStringPool()->Get(text);
}

void AUnitDinosaur::GetActivity(PPropertyValue& value)
{
    if (IsSick() == true && GetCurrentDrive() == 0x11)
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        value = PPropertyValue(locale->Get(ADrivesEnumeration::GetLocaleID(1)));
        return;
    }
    bool isUnconscious = false;
    if (GetCurrentDrive() == 0x10 && (IsComatose() == true || (m_uiActiveFlags & 0x20000000)))
    {
        isUnconscious = true;
    }
    if (isUnconscious == true)
    {
        value = PPropertyValue(Toshi::TSystem::GetLocale()->Get(0x411));
    }
    else
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        value = PPropertyValue(locale->Get(ADrivesEnumeration::GetLocaleID(GetCurrentDrive())));
    }
}

// The disease, or for a dead dinosaur what killed it (cause 4: the disease).
void AUnitDinosaur::GetDiseaseName(PPropertyValue& value)
{
    if (IsSick() == true || m_uiKillCause == 4)
    {
        value = PPropertyValue(Toshi::TSystem::GetLocale()->Get(g_d0e564[m_uiDisease]));
    }
    else if (IsUnitDead())
    {
        value = PPropertyValue(Toshi::TSystem::GetLocale()->Get(m_auKillCauseIDs[m_uiKillCause]));
    }
    else
    {
        value = PPropertyValue(Toshi::TLString());
    }
}

// Wakes the dinosaur up: the rampage ends as well.
void AUnitDinosaur::ClearComatose()
{
    AParams params;
    params.SetNumParams(2);
    params.SetParam(0, AParam(0.0f));
    params.SetParam(1, AParam(false));
    AActiveUnit::SetRampageTime(params);
    if (m_uiActiveFlags & 0x20)
    {
        SetMachineLocked(false);
    }
    m_fRampageTime = 0.0f;
    m_afVar[7] = 0.0f;
}
