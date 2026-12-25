// ADinopediaPointsDialog: finds the widgets of the four points.
#include "ADialogClasses.h"
#include "PGUIDialog.h"

bool ADinopediaPointsDialog::OnActivate()
{
    m_pHeading = m_pDialog->FindNamedChild("Heading");
    m_pIntroText = m_pDialog->FindNamedChild("IntroText");
    m_apPoints[0] = m_pDialog->FindNamedChild("Point1");
    m_apPoints[1] = m_pDialog->FindNamedChild("Point2");
    m_apPoints[2] = m_pDialog->FindNamedChild("Point3");
    m_apPoints[3] = m_pDialog->FindNamedChild("Point4");
    m_apPointTexts[0] = m_pDialog->FindNamedChild("Point1Text");
    m_apPointTexts[1] = m_pDialog->FindNamedChild("Point2Text");
    m_apPointTexts[2] = m_pDialog->FindNamedChild("Point3Text");
    m_apPointTexts[3] = m_pDialog->FindNamedChild("Point4Text");
    UpdatePage();
    return true;
}
