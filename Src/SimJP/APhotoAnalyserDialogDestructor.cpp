// APhotoAnalyserDialog: destruction. The texts of the photos do not stay in the dialog's widgets.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "PGUIDialog.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

APhotoAnalyserDialog::~APhotoAnalyserDialog()
{
    Toshi::TCString labelName;
    Toshi::TCString scoreName;
    for (int i = 1; i <= 12; i++)
    {
        labelName.Format("PhotoLabel%i", i);
        scoreName.Format("PhotoScore%i", i);
        m_pDialog->FindNamedChild(labelName.GetString(0))->SetParameter(0, Toshi::TLString());
        m_pDialog->FindNamedChild(scoreName.GetString(0))->SetParameter(0, Toshi::TLString());
    }
    m_pDialog->FindNamedChild("Penalty")->SetParameter(0, Toshi::TLString());
    m_pDialog->FindNamedChild("TotalScore")->SetParameter(0, Toshi::TLString());
}
