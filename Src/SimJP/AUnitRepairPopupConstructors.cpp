// AUnitRepairPopup and AUnitCleanPopup: construction. In a file of its own: the original calls the base constructors out of line.
#include "ADialogClasses.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

AUnitRepairPopup::AUnitRepairPopup()
    : AUnitDialog("AUnitRepairPopup", static_cast<AGUISystem::DialogLocation>(4))
{
    static Toshi::TLString s_sMoneyFormat = Toshi::TSystem::GetLocale()->Get("FieldFormat_Money");
    m_oFields.InsertTail(new ADialogLabelField("RepairCost", s_sMoneyFormat));
}

AUnitCleanPopup::AUnitCleanPopup()
    : AUnitRepairPopup("AUnitCleanPopup")
{
    Toshi::TSystem::GetCStringPool();
    static Toshi::TLString s_sMoneyFormat = Toshi::TSystem::GetLocale()->Get("FieldFormat_Money");
    m_oFields.InsertTail(new ADialogLabelField("RepairCost", s_sMoneyFormat));
    m_oFields.InsertTail(new ADialogSliderField("CleanPriority", 0.0f, 1.0f, 0.2f, 0));
}
