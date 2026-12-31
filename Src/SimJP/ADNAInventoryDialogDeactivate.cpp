// ADNAInventoryDialog: the end of the dialog.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUIListBox.h"
#include "TLString.h"

extern AApplication g_oTheApp;

bool ADNAInventoryDialog::OnDeactivate()
{
    m_oFocusChangeListener.Disconnect();
    m_oAcquisitionListener.Disconnect();
    m_oSequencingListener.Disconnect();
    m_oRolloverListener.Disconnect();
    m_oItemSelectListener.Disconnect();
    m_oQueueListeners.Disconnect();
    m_pStoredItems->RemoveAllItems();
    Toshi::TLString message;
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(message, 0.0f);
    return AFullScreenDialog::OnDeactivate();
}
