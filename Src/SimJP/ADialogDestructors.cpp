// Destructors of dialogs.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AApplication.h"
#include "ABuildPreviewPopup.h"
#include "ADialogClasses.h"
#include "ADinopediaPopularityDialog.h"
#include "AGUIRenderClasses.h"
#include "AModalDialogState.h"
#include "APhotoAlbum.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

ABuildPreviewPopup::~ABuildPreviewPopup()
{
    g_oTheApp.GetRootTask()->GetARenderer()->RemoveRenderObject(m_pPreviewRenderer);
    delete m_pPreviewRenderer;
    m_pCostLabel->SetParameter(0, Toshi::TLString());
    m_pCountLabel->SetParameter(0, Toshi::TLString());
}

ADNAModificationDialog::~ADNAModificationDialog()
{
}

ADinopediaPopularityDialog::~ADinopediaPopularityDialog()
{
}

AModalDialogState::~AModalDialogState()
{
}

APhotoAlbumDialog::~APhotoAlbumDialog()
{
    m_pPhotoAlbum->RunScheduledDeletions();
    m_pLabel->SetParameter(0, Toshi::TLString());
}

AUnitOrdersPopup::~AUnitOrdersPopup()
{
}

AWindowsControlsOptionsDialog::~AWindowsControlsOptionsDialog()
{
}

AWindowsScreenResDialog::~AWindowsScreenResDialog()
{
}

AWindowsSoundOptionsDialog::~AWindowsSoundOptionsDialog()
{
}

AHeadOfficeGameEventDialog::~AHeadOfficeGameEventDialog()
{
}
