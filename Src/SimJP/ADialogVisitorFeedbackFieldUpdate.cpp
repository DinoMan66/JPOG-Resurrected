// ADialogVisitorFeedbackField: showing the mood of a visitor.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "PPropertyValue.h"
#include "TGUIInterface.h"
#include "TGUIWidget.h"
#include "TSystem.h"

void ADialogVisitorFeedbackField::UpdateImpl(const PPropertyValue& value, bool, bool)
{
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    if (!ms_pFeedbackIcon[0])
    {
        ms_pFeedbackIcon[0] = gui->FindTextureSection(pool->Get("icon_bubble_sat6"));
        ms_pFeedbackIcon[1] = gui->FindTextureSection(pool->Get("icon_bubble_sat3"));
        ms_pFeedbackIcon[2] = gui->FindTextureSection(pool->Get("icon_bubble_sat1"));
    }
    m_pWidget->SetParameter(0, ms_pFeedbackIcon[value.GetInteger()]);
}
