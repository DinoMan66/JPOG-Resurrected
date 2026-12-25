// Destructors of game states.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADissolveState.h"
#include "AMessagePopupState.h"
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "ALoadSaveState.h"
#include "PGUIListBox.h"
#include "PGUIDialog.h"
#include "AGameDialog.h"
#include "ASafariLayingState.h"
#include "APositionArrow.h"
#include "AHeadOfficeDialogState.h"
#include "ABuildPlacementState.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"

ADissolveState::~ADissolveState()
{
    if (m_pNextState)
    {
        delete m_pNextState;
    }
}

AHeadOfficeDialogState::~AHeadOfficeDialogState()
{
}

ALoadSaveStateWin::~ALoadSaveStateWin()
{
    if (m_pSizeLabel)
    {
        m_pSizeLabel->SetParameter(0, Toshi::TLString());
    }
    if (m_pSizeLabel)
    {
        m_pTimeLabel->SetParameter(0, Toshi::TLString());
    }
}

AUnitMaintenanceState::~AUnitMaintenanceState()
{
}

ALoadSaveState::~ALoadSaveState()
{
    if (m_pSizeLabel)
    {
        m_pSizeLabel->SetParameter(0, Toshi::TLString());
    }
    if (m_pTimeLabel)
    {
        m_pTimeLabel->SetParameter(0, Toshi::TLString());
    }
    if (m_pLabel68)
    {
        m_pLabel68->SetParameter(0, Toshi::TLString());
    }
    if (m_pLabel6C)
    {
        m_pLabel6C->SetParameter(0, Toshi::TLString());
    }
    if (m_pGameList)
    {
        m_pGameList->DeleteItemList();
        m_pGameList->RemoveAllItems();
    }
    delete m_pProgressDialog;
    m_pDialog->InvalidateComponentCache(true);
}

ASafariLayingState::~ASafariLayingState()
{
    if (m_pArrow)
    {
        delete m_pArrow;
        m_pArrow = 0;
    }
    DestroyDecals();
    m_oFreeDecals.DeleteAll();
    m_oCosts.DeleteAll();
}

