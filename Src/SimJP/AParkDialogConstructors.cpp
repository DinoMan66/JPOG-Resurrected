// The constructors of the dialogs about the park: the fields they show.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

AParkFinanceDialog::AParkFinanceDialog() : AGameDialog("AParkFinanceDialog", static_cast<AGUISystem::DialogLocation>(2), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    Toshi::TSystem::GetCStringPool();
    Toshi::TLString format = Toshi::TSystem::GetLocale()->Get("FieldFormat_Money");
    m_oFields.InsertTail(new ADialogLabelField("ParkGateIncomeNewQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("ParkGateIncomeLastQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("StructureIncomeNewQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("StructureIncomeLastQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("StructureExpenseNewQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("StructureExpenseLastQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("InfrastructureExpenseNewQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("InfrastructureExpenseLastQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("TotalProfitNewQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("TotalProfitLastQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("DinosaurIncomeNewQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("DinosaurIncomeLastQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("DinosaurAndFatalityExpenseNewQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("DinosaurAndFatalityExpenseLastQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("ResearchExpenseNewQuarter", format));
    m_oFields.InsertTail(new ADialogLabelField("ResearchExpenseLastQuarter", format));
}

AParkGuestbookDialog::AParkGuestbookDialog() : AGameDialog("AParkGuestbookDialog", static_cast<AGUISystem::DialogLocation>(2), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    m_oFields.InsertTail(new ADialogLabelField("VisitorNeutralPopulation"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorViolentPopulation"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorNonViolentPopulation"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorEnvironmentalPopulation"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorNeutralThoughtDesc"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorViolentThoughtDesc"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorNonViolentThoughtDesc"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorEnvironmentalThoughtDesc"));
    m_oFields.InsertTail(new ADialogSliderField("VisitorNeutralSat", 0.0f, 1.0f, 0.1f, 0));
    m_oFields.InsertTail(new ADialogSliderField("VisitorViolentSat", 0.0f, 1.0f, 0.1f, 0));
    m_oFields.InsertTail(new ADialogSliderField("VisitorNonViolentSat", 0.0f, 1.0f, 0.1f, 0));
    m_oFields.InsertTail(new ADialogSliderField("VisitorEnvironmentalSat", 0.0f, 1.0f, 0.1f, 0));
    m_oFields.InsertTail(new ADialogSliderField("VisitorNeutralDExp", 0.0f, 1.0f, 0.1f, 0));
    m_oFields.InsertTail(new ADialogSliderField("VisitorViolentDExp", 0.0f, 1.0f, 0.1f, 0));
    m_oFields.InsertTail(new ADialogSliderField("VisitorNonViolentDExp", 0.0f, 1.0f, 0.1f, 0));
    m_oFields.InsertTail(new ADialogSliderField("VisitorEnvironmentalDExp", 0.0f, 1.0f, 0.1f, 0));
}

AParkSafetyDialog::AParkSafetyDialog() : AGameDialog("AParkSafetyDialog", static_cast<AGUISystem::DialogLocation>(2), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    Toshi::TLString format = Toshi::TSystem::GetLocale()->Get("FieldFormat_Number");
    m_oFields.InsertTail(new ADialogLabelField("BreakoutsTotal", format));
    m_oFields.InsertTail(new ADialogLabelField("BreakoutsRecent", format));
    m_oFields.InsertTail(new ADialogLabelField("VisFatalityTotal", format));
    m_oFields.InsertTail(new ADialogLabelField("VisFatalityRecent", format));
    m_oFields.InsertTail(new ADialogLabelField("StaffFatalityTotal", format));
    m_oFields.InsertTail(new ADialogLabelField("StaffFatalityRecent", format));
    m_oFields.InsertTail(new ADialogSliderField("SecurityRating", 0.0f, 1.0f, 0.1f, 0));
}
