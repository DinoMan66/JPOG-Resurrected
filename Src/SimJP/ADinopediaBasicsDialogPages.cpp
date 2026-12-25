// ADinopediaBasicsDialog: a page with a button for each of its pages.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "ADinopediaMainDialog.h"
#include "ADinopediaPopularityDialog.h"
#include "ADinopediaErasDialog.h"
#include "ADinopediaSizeDialog.h"
#include "ADinopediaDietDialog.h"
#include "ADinopediaDNADialog.h"
#include "ADinopediaCompanionsDialog.h"
#include "ADinopediaState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "PGUIDialog.h"
#include "PGUIPushButton.h"

ADinopediaBasicsDialog::ADinopediaBasicsDialog()
    : ADinopediaDialog("ADinopediaBasicsDialog")
{
    m_iNumDialogs = 6;
    m_apDialogClasses = new const Toshi::TClass*[6];
    m_apDialogClasses[0] = &ADinopediaPopularityDialog::m_sClass;
    m_apDialogClasses[1] = &ADinopediaErasDialog::m_sClass;
    m_apDialogClasses[2] = &ADinopediaSizeDialog::m_sClass;
    m_apDialogClasses[3] = &ADinopediaDietDialog::m_sClass;
    m_apDialogClasses[4] = &ADinopediaDNADialog::m_sClass;
    m_apDialogClasses[5] = &ADinopediaCompanionsDialog::m_sClass;
}

ADinopediaBasicsDialog::~ADinopediaBasicsDialog()
{
    delete[] m_apDialogClasses;
}

bool ADinopediaBasicsDialog::OnActivate()
{
    ConnectPushButton(m_oPopularityListener, m_pDialog, "Popularity", this, OnPopularityAction);
    ConnectPushButton(m_oErasListener, m_pDialog, "Eras", this, OnErasAction);
    ConnectPushButton(m_oSizeListener, m_pDialog, "Size", this, OnSizeAction);
    ConnectPushButton(m_oDietListener, m_pDialog, "Diet", this, OnDietAction);
    ConnectPushButton(m_oDNAListener, m_pDialog, "DNA", this, OnDNAAction);
    ConnectPushButton(m_oCompanionsListener, m_pDialog, "Companions", this, OnCompanionsAction);
    return ADinopediaDialog::OnActivate();
}

bool ADinopediaBasicsDialog::OnDeactivate()
{
    m_oPopularityListener.Disconnect();
    m_oErasListener.Disconnect();
    m_oSizeListener.Disconnect();
    m_oDietListener.Disconnect();
    m_oDNAListener.Disconnect();
    m_oCompanionsListener.Disconnect();
    return ADinopediaDialog::OnDeactivate();
}

bool ADinopediaBasicsDialog::OnPopularityAction(ADinopediaBasicsDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 0;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaBasicsDialog::OnErasAction(ADinopediaBasicsDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 1;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaBasicsDialog::OnSizeAction(ADinopediaBasicsDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 2;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaBasicsDialog::OnDietAction(ADinopediaBasicsDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 3;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaBasicsDialog::OnDNAAction(ADinopediaBasicsDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 4;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}

bool ADinopediaBasicsDialog::OnCompanionsAction(ADinopediaBasicsDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_iCurDialog = 5;
    ARootStateController* controller = g_oApplication.GetRootTask()->GetRootStateController();
    controller->TransferControl(new ADinopediaState(&dialog->GetNextDialog()));
    return true;
}
