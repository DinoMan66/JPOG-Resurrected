// ADinopediaDialog: the base class of the pages.
#include "ADinopediaDialog.h"

ADinopediaDialog::ADinopediaDialog()
    : AFullScreenDialog("ADinopediaDialog"),
      m_iCurDialog(0),
      m_iNumDialogs(0),
      m_apDialogClasses(0)
{
    m_eLocation = static_cast<AGUISystem::DialogLocation>(5);
}

ADinopediaDialog::ADinopediaDialog(const char* name)
    : AFullScreenDialog(name),
      m_iCurDialog(0),
      m_iNumDialogs(0),
      m_apDialogClasses(0)
{
    m_eLocation = static_cast<AGUISystem::DialogLocation>(5);
}
