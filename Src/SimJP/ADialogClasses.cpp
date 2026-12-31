// ADialogClasses: class registration functions of the dialogs, popups and dialog fields.
#include "ADialogClasses.h"
#include "TNewDelete.h"
#include "ARootStateController.h"
#include "ARootState.h"
#include "AParkManager.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "PPropertyValue.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TGUIWidgetAction.h"

void __stdcall ADNAInventoryDialog::DeinitialiseStatic()
{
}

void __stdcall ADNAInventoryDialog::InitialiseStatic()
{
}

TClass& ADNAInventoryDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADNAModificationDialog::DeinitialiseStatic()
{
}

void __stdcall ADNAModificationDialog::InitialiseStatic()
{
}

TClass& ADNAModificationDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADialogCycleField::DeinitialiseStatic()
{
}

void __stdcall ADialogCycleField::InitialiseStatic()
{
}

TClass& ADialogCycleField::GetClass() const
{
    return m_sClass;
}

void __stdcall ADialogFieldManager::DeinitialiseStatic()
{
}

void __stdcall ADialogFieldManager::InitialiseStatic()
{
}

TClass& ADialogFieldManager::GetClass() const
{
    return m_sClass;
}

void __stdcall ADialogLabelField::DeinitialiseStatic()
{
}

void __stdcall ADialogLabelField::InitialiseStatic()
{
}

TClass& ADialogLabelField::GetClass() const
{
    return m_sClass;
}

void __stdcall ADialogPictureField::DeinitialiseStatic()
{
}

void __stdcall ADialogPictureField::InitialiseStatic()
{
}

TClass& ADialogPictureField::GetClass() const
{
    return m_sClass;
}

void __stdcall ADialogSliderField::DeinitialiseStatic()
{
}

void __stdcall ADialogSliderField::InitialiseStatic()
{
}

TClass& ADialogSliderField::GetClass() const
{
    return m_sClass;
}

void __stdcall ADialogVisibleDinosField::DeinitialiseStatic()
{
}

void __stdcall ADialogVisibleDinosField::InitialiseStatic()
{
}

TClass& ADialogVisibleDinosField::GetClass() const
{
    return m_sClass;
}

void __stdcall ADialogVisitorFeedbackField::DeinitialiseStatic()
{
}

void __stdcall ADialogVisitorFeedbackField::InitialiseStatic()
{
}

TClass& ADialogVisitorFeedbackField::GetClass() const
{
    return m_sClass;
}

void __stdcall ADinoSummaryDialog::DeinitialiseStatic()
{
}

void __stdcall ADinoSummaryDialog::InitialiseStatic()
{
}

TClass& ADinoSummaryDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADinopediaBasicsDialog::DeinitialiseStatic()
{
}

void __stdcall ADinopediaBasicsDialog::InitialiseStatic()
{
}

TClass& ADinopediaBasicsDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADinopediaDiseasesDialog::DeinitialiseStatic()
{
}

void __stdcall ADinopediaDiseasesDialog::InitialiseStatic()
{
}

TClass& ADinopediaDiseasesDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADinopediaEnvironmentDialog::DeinitialiseStatic()
{
}

void __stdcall ADinopediaEnvironmentDialog::InitialiseStatic()
{
}

TClass& ADinopediaEnvironmentDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADinopediaExperienceDialog::DeinitialiseStatic()
{
}

void __stdcall ADinopediaExperienceDialog::InitialiseStatic()
{
}

TClass& ADinopediaExperienceDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADinopediaManagementDialog::DeinitialiseStatic()
{
}

void __stdcall ADinopediaManagementDialog::InitialiseStatic()
{
}

TClass& ADinopediaManagementDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADinopediaPointsDialog::DeinitialiseStatic()
{
}

void __stdcall ADinopediaPointsDialog::InitialiseStatic()
{
}

TClass& ADinopediaPointsDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADinopediaSecurityMeasuresDialog::DeinitialiseStatic()
{
}

void __stdcall ADinopediaSecurityMeasuresDialog::InitialiseStatic()
{
}

TClass& ADinopediaSecurityMeasuresDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ADinopediaVisionDialog::DeinitialiseStatic()
{
}

void __stdcall ADinopediaVisionDialog::InitialiseStatic()
{
}

TClass& ADinopediaVisionDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AEntertainmentSummaryDialog::DeinitialiseStatic()
{
}

void __stdcall AEntertainmentSummaryDialog::InitialiseStatic()
{
}

TClass& AEntertainmentSummaryDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AFossilHuntDialog::DeinitialiseStatic()
{
}

void __stdcall AFossilHuntDialog::InitialiseStatic()
{
}

TClass& AFossilHuntDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AFossilMarketDialog::DeinitialiseStatic()
{
}

void __stdcall AFossilMarketDialog::InitialiseStatic()
{
}

TClass& AFossilMarketDialog::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AFullScreenDialog)

void __stdcall AHeadOfficeGameEventDialog::DeinitialiseStatic()
{
}

void __stdcall AHeadOfficeGameEventDialog::InitialiseStatic()
{
}

TClass& AHeadOfficeGameEventDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AHeadOfficeMainDialog::DeinitialiseStatic()
{
}

void __stdcall AHeadOfficeMainDialog::InitialiseStatic()
{
}

TClass& AHeadOfficeMainDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AHeadOfficeObjectivesDialog::DeinitialiseStatic()
{
}

void __stdcall AHeadOfficeObjectivesDialog::InitialiseStatic()
{
}

TClass& AHeadOfficeObjectivesDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AParkFinanceDialog::DeinitialiseStatic()
{
}

void __stdcall AParkFinanceDialog::InitialiseStatic()
{
}

TClass& AParkFinanceDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AParkGuestbookDialog::DeinitialiseStatic()
{
}

void __stdcall AParkGuestbookDialog::InitialiseStatic()
{
}

TClass& AParkGuestbookDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AParkSafetyDialog::DeinitialiseStatic()
{
}

void __stdcall AParkSafetyDialog::InitialiseStatic()
{
}

TClass& AParkSafetyDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall APhotoAlbumDialog::DeinitialiseStatic()
{
}

void __stdcall APhotoAlbumDialog::InitialiseStatic()
{
}

TClass& APhotoAlbumDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall APhotoAnalyserDialog::DeinitialiseStatic()
{
}

void __stdcall APhotoAnalyserDialog::InitialiseStatic()
{
}

TClass& APhotoAnalyserDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AResearchDialog::DeinitialiseStatic()
{
}

void __stdcall AResearchDialog::InitialiseStatic()
{
}

TClass& AResearchDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall ATutorialPopup::DeinitialiseStatic()
{
}

void __stdcall ATutorialPopup::InitialiseStatic()
{
}

TClass& ATutorialPopup::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitBuildingDialog)

void __stdcall AUnitCleanPopup::DeinitialiseStatic()
{
}

void __stdcall AUnitCleanPopup::InitialiseStatic()
{
}

TClass& AUnitCleanPopup::GetClass() const
{
    return m_sClass;
}

void __stdcall AUnitDinosaurDebugDialog::DeinitialiseStatic()
{
}

void __stdcall AUnitDinosaurDebugDialog::InitialiseStatic()
{
}

TClass& AUnitDinosaurDebugDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AUnitDinosaurDialog::DeinitialiseStatic()
{
}

void __stdcall AUnitDinosaurDialog::InitialiseStatic()
{
}

TClass& AUnitDinosaurDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AUnitOrdersPopup::DeinitialiseStatic()
{
}

void __stdcall AUnitOrdersPopup::InitialiseStatic()
{
}

TClass& AUnitOrdersPopup::GetClass() const
{
    return m_sClass;
}

void __stdcall AUnitRangerDepotVaccineDialog::DeinitialiseStatic()
{
}

void __stdcall AUnitRangerDepotVaccineDialog::InitialiseStatic()
{
}

TClass& AUnitRangerDepotVaccineDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AUnitRepairPopup::DeinitialiseStatic()
{
}

void __stdcall AUnitRepairPopup::InitialiseStatic()
{
}

TClass& AUnitRepairPopup::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitStaffDialog)

void __stdcall AWeatherForecastPopup::DeinitialiseStatic()
{
}

void __stdcall AWeatherForecastPopup::InitialiseStatic()
{
}

TClass& AWeatherForecastPopup::GetClass() const
{
    return m_sClass;
}

void __stdcall AWindowsControlsOptionsDialog::DeinitialiseStatic()
{
}

void __stdcall AWindowsControlsOptionsDialog::InitialiseStatic()
{
}

TClass& AWindowsControlsOptionsDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AWindowsOptionsDialog::DeinitialiseStatic()
{
}

void __stdcall AWindowsOptionsDialog::InitialiseStatic()
{
}

TClass& AWindowsOptionsDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AWindowsScreenResDialog::DeinitialiseStatic()
{
}

void __stdcall AWindowsScreenResDialog::InitialiseStatic()
{
}

TClass& AWindowsScreenResDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AWindowsSoundOptionsDialog::DeinitialiseStatic()
{
}

void __stdcall AWindowsSoundOptionsDialog::InitialiseStatic()
{
}

TClass& AWindowsSoundOptionsDialog::GetClass() const
{
    return m_sClass;
}

void __stdcall AWindowsVideoOptionsDialog::DeinitialiseStatic()
{
}

void __stdcall AWindowsVideoOptionsDialog::InitialiseStatic()
{
}

TClass& AWindowsVideoOptionsDialog::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall ADinoSummaryDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinoSummaryDialog;
}

Toshi::TObject* __stdcall ADinoSummaryDialog::CreateObject()
{
    return new ADinoSummaryDialog;
}

Toshi::TObject* __stdcall ADNAInventoryDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADNAInventoryDialog;
}

Toshi::TObject* __stdcall ADNAInventoryDialog::CreateObject()
{
    return new ADNAInventoryDialog;
}

Toshi::TObject* __stdcall ADNAModificationDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADNAModificationDialog;
}

Toshi::TObject* __stdcall ADNAModificationDialog::CreateObject()
{
    return new ADNAModificationDialog;
}

Toshi::TObject* __stdcall AEntertainmentSummaryDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AEntertainmentSummaryDialog;
}

Toshi::TObject* __stdcall AEntertainmentSummaryDialog::CreateObject()
{
    return new AEntertainmentSummaryDialog;
}

Toshi::TObject* __stdcall AFossilMarketDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AFossilMarketDialog;
}

Toshi::TObject* __stdcall AFossilMarketDialog::CreateObject()
{
    return new AFossilMarketDialog;
}

Toshi::TObject* __stdcall AParkFinanceDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AParkFinanceDialog;
}

Toshi::TObject* __stdcall AParkFinanceDialog::CreateObject()
{
    return new AParkFinanceDialog;
}

Toshi::TObject* __stdcall AParkGuestbookDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AParkGuestbookDialog;
}

Toshi::TObject* __stdcall AParkGuestbookDialog::CreateObject()
{
    return new AParkGuestbookDialog;
}

Toshi::TObject* __stdcall AParkSafetyDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AParkSafetyDialog;
}

Toshi::TObject* __stdcall AParkSafetyDialog::CreateObject()
{
    return new AParkSafetyDialog;
}

Toshi::TObject* __stdcall AResearchDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AResearchDialog;
}

Toshi::TObject* __stdcall AResearchDialog::CreateObject()
{
    return new AResearchDialog;
}

Toshi::TObject* __stdcall AUnitDinosaurDebugDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitDinosaurDebugDialog;
}

Toshi::TObject* __stdcall AUnitDinosaurDebugDialog::CreateObject()
{
    return new AUnitDinosaurDebugDialog;
}

Toshi::TObject* __stdcall AUnitDinosaurDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitDinosaurDialog;
}

Toshi::TObject* __stdcall AUnitDinosaurDialog::CreateObject()
{
    return new AUnitDinosaurDialog;
}

Toshi::TObject* __stdcall AWindowsControlsOptionsDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AWindowsControlsOptionsDialog;
}

Toshi::TObject* __stdcall AWindowsControlsOptionsDialog::CreateObject()
{
    return new AWindowsControlsOptionsDialog;
}

Toshi::TObject* __stdcall AWindowsOptionsDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AWindowsOptionsDialog;
}

Toshi::TObject* __stdcall AWindowsOptionsDialog::CreateObject()
{
    return new AWindowsOptionsDialog;
}

Toshi::TObject* __stdcall AWindowsScreenResDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AWindowsScreenResDialog;
}

Toshi::TObject* __stdcall AWindowsScreenResDialog::CreateObject()
{
    return new AWindowsScreenResDialog;
}

Toshi::TObject* __stdcall AWindowsSoundOptionsDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AWindowsSoundOptionsDialog;
}

Toshi::TObject* __stdcall AWindowsSoundOptionsDialog::CreateObject()
{
    return new AWindowsSoundOptionsDialog;
}

Toshi::TObject* __stdcall AWindowsVideoOptionsDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AWindowsVideoOptionsDialog;
}

Toshi::TObject* __stdcall AWindowsVideoOptionsDialog::CreateObject()
{
    return new AWindowsVideoOptionsDialog;
}

Toshi::TObject* __stdcall ATutorialPopup::CreateObjectInPlace(void* memory)
{
    return new (memory) ATutorialPopup;
}

Toshi::TObject* __stdcall ATutorialPopup::CreateObject()
{
    return new ATutorialPopup;
}

Toshi::TObject* __stdcall AUnitCleanPopup::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitCleanPopup;
}

Toshi::TObject* __stdcall AUnitCleanPopup::CreateObject()
{
    return new AUnitCleanPopup;
}

Toshi::TObject* __stdcall AUnitOrdersPopup::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitOrdersPopup;
}

Toshi::TObject* __stdcall AUnitOrdersPopup::CreateObject()
{
    return new AUnitOrdersPopup;
}

Toshi::TObject* __stdcall AUnitRangerDepotVaccineDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitRangerDepotVaccineDialog;
}

Toshi::TObject* __stdcall AUnitRangerDepotVaccineDialog::CreateObject()
{
    return new AUnitRangerDepotVaccineDialog;
}

Toshi::TObject* __stdcall AUnitRepairPopup::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitRepairPopup;
}

Toshi::TObject* __stdcall AUnitRepairPopup::CreateObject()
{
    return new AUnitRepairPopup;
}

Toshi::TObject* __stdcall AWeatherForecastPopup::CreateObjectInPlace(void* memory)
{
    return new (memory) AWeatherForecastPopup;
}

Toshi::TObject* __stdcall AWeatherForecastPopup::CreateObject()
{
    return new AWeatherForecastPopup;
}

Toshi::TObject* __stdcall ADialogCycleField::CreateObjectInPlace(void* memory)
{
    return new (memory) ADialogCycleField;
}

Toshi::TObject* __stdcall ADialogCycleField::CreateObject()
{
    return new ADialogCycleField;
}

Toshi::TObject* __stdcall ADialogFieldManager::CreateObjectInPlace(void* memory)
{
    return new (memory) ADialogFieldManager;
}

Toshi::TObject* __stdcall ADialogFieldManager::CreateObject()
{
    return new ADialogFieldManager;
}

Toshi::TObject* __stdcall ADialogLabelField::CreateObjectInPlace(void* memory)
{
    return new (memory) ADialogLabelField;
}

Toshi::TObject* __stdcall ADialogLabelField::CreateObject()
{
    return new ADialogLabelField;
}

Toshi::TObject* __stdcall ADialogPictureField::CreateObjectInPlace(void* memory)
{
    return new (memory) ADialogPictureField;
}

Toshi::TObject* __stdcall ADialogPictureField::CreateObject()
{
    return new ADialogPictureField;
}

Toshi::TObject* __stdcall ADialogSliderField::CreateObjectInPlace(void* memory)
{
    return new (memory) ADialogSliderField;
}

Toshi::TObject* __stdcall ADialogSliderField::CreateObject()
{
    return new ADialogSliderField;
}

Toshi::TObject* __stdcall ADialogVisibleDinosField::CreateObjectInPlace(void* memory)
{
    return new (memory) ADialogVisibleDinosField;
}

Toshi::TObject* __stdcall ADialogVisibleDinosField::CreateObject()
{
    return new ADialogVisibleDinosField;
}

Toshi::TObject* __stdcall ADialogVisitorFeedbackField::CreateObjectInPlace(void* memory)
{
    return new (memory) ADialogVisitorFeedbackField;
}

Toshi::TObject* __stdcall ADialogVisitorFeedbackField::CreateObject()
{
    return new ADialogVisitorFeedbackField;
}

Toshi::TObject* __stdcall AFossilHuntDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AFossilHuntDialog;
}

Toshi::TObject* __stdcall AFossilHuntDialog::CreateObject()
{
    return new AFossilHuntDialog;
}

Toshi::TObject* __stdcall ADinopediaBasicsDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinopediaBasicsDialog;
}

Toshi::TObject* __stdcall ADinopediaBasicsDialog::CreateObject()
{
    return new ADinopediaBasicsDialog;
}

Toshi::TObject* __stdcall ADinopediaDiseasesDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinopediaDiseasesDialog;
}

Toshi::TObject* __stdcall ADinopediaDiseasesDialog::CreateObject()
{
    return new ADinopediaDiseasesDialog;
}

Toshi::TObject* __stdcall ADinopediaEnvironmentDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinopediaEnvironmentDialog;
}

Toshi::TObject* __stdcall ADinopediaEnvironmentDialog::CreateObject()
{
    return new ADinopediaEnvironmentDialog;
}

Toshi::TObject* __stdcall ADinopediaExperienceDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinopediaExperienceDialog;
}

Toshi::TObject* __stdcall ADinopediaExperienceDialog::CreateObject()
{
    return new ADinopediaExperienceDialog;
}

Toshi::TObject* __stdcall ADinopediaManagementDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinopediaManagementDialog;
}

Toshi::TObject* __stdcall ADinopediaManagementDialog::CreateObject()
{
    return new ADinopediaManagementDialog;
}

Toshi::TObject* __stdcall ADinopediaPointsDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinopediaPointsDialog;
}

Toshi::TObject* __stdcall ADinopediaPointsDialog::CreateObject()
{
    return new ADinopediaPointsDialog;
}

Toshi::TObject* __stdcall ADinopediaVisionDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinopediaVisionDialog;
}

Toshi::TObject* __stdcall ADinopediaVisionDialog::CreateObject()
{
    return new ADinopediaVisionDialog;
}

Toshi::TObject* __stdcall AHeadOfficeGameEventDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AHeadOfficeGameEventDialog;
}

Toshi::TObject* __stdcall AHeadOfficeGameEventDialog::CreateObject()
{
    return new AHeadOfficeGameEventDialog;
}

Toshi::TObject* __stdcall AHeadOfficeMainDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AHeadOfficeMainDialog;
}

Toshi::TObject* __stdcall AHeadOfficeMainDialog::CreateObject()
{
    return new AHeadOfficeMainDialog;
}

Toshi::TObject* __stdcall AHeadOfficeObjectivesDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) AHeadOfficeObjectivesDialog;
}

Toshi::TObject* __stdcall AHeadOfficeObjectivesDialog::CreateObject()
{
    return new AHeadOfficeObjectivesDialog;
}

Toshi::TObject* __stdcall APhotoAlbumDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) APhotoAlbumDialog;
}

Toshi::TObject* __stdcall APhotoAlbumDialog::CreateObject()
{
    return new APhotoAlbumDialog;
}

Toshi::TObject* __stdcall APhotoAnalyserDialog::CreateObjectInPlace(void* memory)
{
    return new (memory) APhotoAnalyserDialog;
}

Toshi::TObject* __stdcall APhotoAnalyserDialog::CreateObject()
{
    return new APhotoAnalyserDialog;
}

void ADinoSummaryDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
}

void ADNAModificationDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
}

void AFossilMarketDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
}

void AParkFinanceDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
}

bool AUnitBuildingDialog::OnActivate()
{
    return AUnitDialog::OnActivate();
}

void AUnitStaffDialog::UpdateFields()
{
    AUnitDialog::UpdateFields();
}

bool AWindowsScreenResDialog::OnDeactivate()
{
    return AGameDialog::OnDeactivate();
}

void AWindowsSoundOptionsDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
}

void AWindowsVideoOptionsDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
}

bool AWindowsVideoOptionsDialog::OnDeactivate()
{
    return AGameDialog::OnDeactivate();
}

void AWeatherForecastPopup::UpdateFields()
{
    AGameDialog::UpdateFields();
}

void AHeadOfficeMainDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
}

bool AHeadOfficeMainDialog::OnDeactivate()
{
    return AFullScreenDialog::OnDeactivate();
}

bool AHeadOfficeMainDialog::OnActivate()
{
    return AFullScreenDialog::OnActivate();
}

void AHeadOfficeObjectivesDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
}

bool AHeadOfficeObjectivesDialog::OnDeactivate()
{
    return AFullScreenDialog::OnDeactivate();
}

bool APhotoAlbumDialog::Create()
{
    return AGameDialog::Create();
}

bool ADNAInventoryDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool AFossilMarketDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool AParkFinanceDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool AResearchDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool AWindowsSoundOptionsDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool AWindowsVideoOptionsDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool AHeadOfficeMainDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool AHeadOfficeObjectivesDialog::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool __stdcall AWindowsVideoOptionsDialog::OnSlider(AWindowsVideoOptionsDialog* self, PGUISliderBar* sender, Toshi::TGUIValueChangeEvent* event)
{
    return self->OnSlider(sender, event);
}

bool __stdcall AWindowsVideoOptionsDialog::OnAction(AWindowsVideoOptionsDialog* self, PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    return self->OnAction(sender, event);
}

bool __stdcall AWindowsVideoOptionsDialog::OnSelection(AWindowsVideoOptionsDialog* self, PGUIListBox* sender, Toshi::PGUIItemChangeEvent* event)
{
    return self->OnSelection(sender, event);
}

bool __stdcall AUnitOrdersPopup::OnActionEvent(AUnitOrdersPopup* self, PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    return self->OnActionEvent(sender, event);
}

bool __stdcall AHeadOfficeObjectivesDialog::OnRowChange(AHeadOfficeObjectivesDialog*, PGUITableBox*, Toshi::PGUIRowChangeEvent*)
{
    return true;
}

bool __stdcall APhotoAlbumDialog::OnSaveEvent(APhotoAlbumDialog*, PGUIButton*, Toshi::TGUIActionEvent*)
{
    return true;
}

bool __stdcall AFossilHuntDialog::OnButtonBuyTeamAction(AFossilHuntDialog* self, PGUIPushButton* sender, Toshi::TGUIActionEvent* event)
{
    self->OnBuyTeam();
    return true;
}

bool AUnitBuildingDialog::OnDeactivate()
{
    m_bUnk6D = false;
    m_bUnk6C = false;
    return AUnitDialog::OnDeactivate();
}

void AHeadOfficeGameEventDialog::SetShouldFadeIn(bool fadeIn)
{
    m_bShouldFadeIn = fadeIn;
    m_fFadeAlpha = 1.0f;
}

bool __stdcall ADinoSummaryDialog::OnSequencingCompleted(ADinoSummaryDialog* self, ADNAManager* sender, ADNAManager::SequencingCompletedEvent* event)
{
    self->RefreshTable();
    return true;
}

bool __stdcall ADNAInventoryDialog::OnSequencingCompleted(ADNAInventoryDialog* self, ADNAManager* sender, ADNAManager::SequencingCompletedEvent* event)
{
    self->UpdateAll();
    return true;
}

bool __stdcall ADNAInventoryDialog::OnSequenceItemConfirm(ADNAInventoryDialog* dialog, AMessagePopupState* popup,
                                                          AMessagePopupState::ResponseEvent* event)
{
    return true;
}

AParkFinanceDialog::~AParkFinanceDialog()
{
}

AParkGuestbookDialog::~AParkGuestbookDialog()
{
}

AParkSafetyDialog::~AParkSafetyDialog()
{
}

ATutorialPopup::~ATutorialPopup()
{
}

AUnitRepairPopup::AUnitRepairPopup(const char* name)
    : AUnitDialog(name, (AGUISystem::DialogLocation)4)
{
}

AUnitRepairPopup::~AUnitRepairPopup()
{
}


AUnitDinosaurDialog::~AUnitDinosaurDialog()
{
}

AUnitRangerDepotVaccineDialog::~AUnitRangerDepotVaccineDialog()
{
}

AUnitStaffDialog::AUnitStaffDialog(AUnitFactoryUnitType* unitType)
    : AUnitDialog(unitType, (AGUISystem::DialogLocation)3)
{
}

AUnitStaffDialog::AUnitStaffDialog(const char* name)
    : AUnitDialog(name, (AGUISystem::DialogLocation)3)
{
}

AUnitStaffDialog::~AUnitStaffDialog()
{
}

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaBasicsDialog::GetType() const
{
    return (ADinopediaDialog::DINOPEDIA_TYPE)2;
}

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaDiseasesDialog::GetType() const
{
    return (ADinopediaDialog::DINOPEDIA_TYPE)4;
}

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaEnvironmentDialog::GetType() const
{
    return (ADinopediaDialog::DINOPEDIA_TYPE)4;
}

ADinopediaDialog::DINOPEDIA_TYPE ADinopediaExperienceDialog::GetType() const
{
    return (ADinopediaDialog::DINOPEDIA_TYPE)4;
}

// Commands 4 to 6 are swallowed while the analyser is open.
bool APhotoAnalyserDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    bool handled = false;
    if (command == 4 || command == 5 || command == 6)
    {
        handled = true;
    }
    if (!handled)
    {
        return AGameDialog::ProcessCommand(command, widget);
    }
    return handled;
}

bool __stdcall AWindowsControlsOptionsDialog::OnCancelButtonAction(AWindowsControlsOptionsDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    ARootStateController::ms_pRootStateController->GetCurrentGameState().RemoveSelf();
    return true;
}

bool __stdcall AWindowsScreenResDialog::OnCancelButtonAction(AWindowsScreenResDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    ARootStateController::ms_pRootStateController->GetCurrentGameState().RemoveSelf();
    return true;
}

bool ADNAModificationDialog::IsValidDinoType(int type) const
{
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    int numTypes = dinoList->GetNumDinoTypes();
    if (type < 0 || type >= numTypes)
    {
        return false;
    }
    // only ordinary species whose DNA is complete can be modified
    const ADinoInfo* info = dinoList->GetDinoInfo(type);
    if (info->IsSpecial() != true && info->GetDNALevel() == 100)
    {
        return true;
    }
    return false;
}

void __stdcall ADialogFieldManager::TranslateScale100(const PPropertyValue& value, PPropertyValue& result)
{
    result = value.GetFloat() * 100.0f;
}

void AWindowsScreenResDialog::SetGUIDialog(const char* name)
{
    m_pDialog = AGUISystem::GetGUISystem()->GetSkuDialog(name);
    m_pDialog->SetEnabled(true);
}

extern AApplication g_oTheApp;

bool __stdcall APhotoAnalyserDialog::OnOKButton(APhotoAnalyserDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    return true;
}

bool __stdcall ADNAModificationDialog::OnSpeciesSelect(ADNAModificationDialog* dialog, Toshi::TGUIWidgetAction* action, Toshi::TGUIWidgetAction::Event* event)
{
    dialog->EnableSliders(true);
    return true;
}

void __stdcall ADialogFieldManager::TranslateNegate(const PPropertyValue& value, PPropertyValue& result)
{
    if (value.GetType() == PPropertyValue::TYPE_FLOAT)
    {
        result.SetFloat(-value.GetFloat());
    }
    else if (value.GetType() == PPropertyValue::TYPE_INT)
    {
        result.SetInteger(-value.GetInteger());
    }
    else
    {
        result = value;
    }
}

void __stdcall ADialogFieldManager::TranslateFloatToInt(const PPropertyValue& value, PPropertyValue& result)
{
    result.SetInteger(static_cast<int>(value.GetFloat()));
}
