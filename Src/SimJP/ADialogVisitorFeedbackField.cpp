// ADialogVisitorFeedbackField (SimJP.exe): one field of a dialog.
#include "ADialogClasses.h"
#include "PGUIDialog.h"

bool ADialogVisitorFeedbackField::Deserialise(const char* data, const PProperties* properties)
{
    return ADialogField::Deserialise(data, properties);
}

void ADialogVisitorFeedbackField::Connect(AGameDialog* dialog)
{
    m_pDialog = dialog;
    m_pWidget = dialog->GetGUIDialog()->FindNamedChild(GetGUIName());
}
