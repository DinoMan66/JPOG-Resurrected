// ADinopediaMainDialog: a page with a button for each of its pages.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "ADinopediaMainDialog.h"
#include "ADinopediaVisitorDialog.h"
#include "ADinopediaSpeciesListDialog.h"
#include "ADinopediaState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "PGUIDialog.h"
#include "PGUIPushButton.h"

ADinopediaMainDialog::ADinopediaMainDialog()
    : ADinopediaDialog("ADinopediaDialog")
{
    m_iNumDialogs = 4;
    m_apDialogClasses = new const Toshi::TClass*[4];
    m_apDialogClasses[0] = &ADinopediaBasicsDialog::m_sClass;
    m_apDialogClasses[1] = &ADinopediaSpeciesListDialog::m_sClass;
    m_apDialogClasses[2] = &ADinopediaDiseasesDialog::m_sClass;
    m_apDialogClasses[3] = &ADinopediaManagementDialog::m_sClass;
}

ADinopediaMainDialog::~ADinopediaMainDialog()
{
    delete[] m_apDialogClasses;
}

bool ADinopediaMainDialog::OnActivate()
{
    ConnectPushButton(m_oBasicsListener, m_pDialog, "Basics", this, OnBasicsAction);
    ConnectPushButton(m_oSpeciesListener, m_pDialog, "Species", this, OnSpeciesAction);
    ConnectPushButton(m_oDiseaseListener, m_pDialog, "Diseases", this, OnDiseaseAction);
    ConnectPushButton(m_oManagementListener, m_pDialog, "Management", this, OnManagementAction);
    return ADinopediaDialog::OnActivate();
}

bool ADinopediaMainDialog::OnDeactivate()
{
    m_oBasicsListener.Disconnect();
    m_oSpeciesListener.Disconnect();
    m_oDiseaseListener.Disconnect();
    m_oManagementListener.Disconnect();
    return ADinopediaDialog::OnDeactivate();
}

bool ADinopediaMainDialog::OnBasicsAction(ADinopediaMainDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 0;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaMainDialog::OnSpeciesAction(ADinopediaMainDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 1;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaMainDialog::OnDiseaseAction(ADinopediaMainDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 2;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaMainDialog::OnManagementAction(ADinopediaMainDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 3;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}
