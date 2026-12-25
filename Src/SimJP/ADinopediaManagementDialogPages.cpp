// ADinopediaManagementDialog: a page with a button for each of its pages.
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

ADinopediaManagementDialog::ADinopediaManagementDialog()
    : ADinopediaDialog("ADinopediaManagementDialog")
{
    m_iNumDialogs = 5;
    m_apDialogClasses = new const Toshi::TClass*[5];
    m_apDialogClasses[0] = &ADinopediaVisionDialog::m_sClass;
    m_apDialogClasses[1] = &ADinopediaVisitorDialog::m_sClass;
    m_apDialogClasses[2] = &ADinopediaExperienceDialog::m_sClass;
    m_apDialogClasses[3] = &ADinopediaEnvironmentDialog::m_sClass;
    m_apDialogClasses[4] = &ADinopediaSecurityMeasuresDialog::m_sClass;
}

ADinopediaManagementDialog::~ADinopediaManagementDialog()
{
    delete[] m_apDialogClasses;
}

bool ADinopediaManagementDialog::OnActivate()
{
    ConnectPushButton(m_oVisionListener, m_pDialog, "Vision", this, OnVisionAction);
    ConnectPushButton(m_oVisitorListener, m_pDialog, "Visitor", this, OnVisitorAction);
    ConnectPushButton(m_oExperienceListener, m_pDialog, "Experience", this, OnExperienceAction);
    ConnectPushButton(m_oEnvironmentListener, m_pDialog, "Environment", this, OnEnvironmentAction);
    ConnectPushButton(m_oSecurityListener, m_pDialog, "Security", this, OnSecurityAction);
    return ADinopediaDialog::OnActivate();
}

bool ADinopediaManagementDialog::OnDeactivate()
{
    m_oVisionListener.Disconnect();
    m_oVisitorListener.Disconnect();
    m_oExperienceListener.Disconnect();
    m_oEnvironmentListener.Disconnect();
    m_oSecurityListener.Disconnect();
    return ADinopediaDialog::OnDeactivate();
}

bool ADinopediaManagementDialog::OnVisionAction(ADinopediaManagementDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 0;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaManagementDialog::OnVisitorAction(ADinopediaManagementDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 1;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaManagementDialog::OnExperienceAction(ADinopediaManagementDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 2;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaManagementDialog::OnEnvironmentAction(ADinopediaManagementDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 3;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaManagementDialog::OnSecurityAction(ADinopediaManagementDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 4;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}
