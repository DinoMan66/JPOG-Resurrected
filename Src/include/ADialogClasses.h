// ADialogClasses (SimJP.exe): the dialogs, popups and dialog fields. Only the class registration functions are decompiled so far; members and each
// direct base class (declared as Toshi::TObject, the root of every registered class) are not recovered yet.
#ifndef ADIALOGCLASSES_H
#define ADIALOGCLASSES_H
#include "ADinopediaTextDialog.h"
#include "ADialogField.h"
#include "AStructureSummaryDialog.h"
#include "ADNAManager.h"
#include "AResearchManager.h"
#include "AMessagePopup.h"
#include "AUnitDialog.h"
#include "AGameDialog.h"
#include "AFullScreenDialog.h"
#include "TObject.h"
#include "ADinopediaDialog.h"

class ADNAManager;

class PGUIPushButton;

class AResearchManager;

class AMessagePopupState;

namespace Toshi
{
class PGUIRowChangeEvent;
}

class PGUITableBox;
class PPropertyValue;

namespace Toshi
{
class PGUIItemChangeEvent;
}

class PGUIListBox;

namespace Toshi
{
class TGUIActionEvent;
}

class PGUIButton;

namespace Toshi
{
class TGUIValueChangeEvent;
}

class PGUISliderBar;

namespace Toshi
{
class TGUIWidget;
}

using Toshi::TClass;
using Toshi::TObject;

class ADNAInventoryDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(ADNAInventoryDialog)

public:
    ADNAInventoryDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x11C];

public:
    virtual bool OnUpdate(float deltaTime);

protected:

protected:
    void UpdateAll();

protected:
    static bool __stdcall OnSequencingCompleted(ADNAInventoryDialog*, ADNAManager*, ADNAManager::SequencingCompletedEvent*);
};

class ADNAModificationDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(ADNAModificationDialog)

public:
    ADNAModificationDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0xCC];

protected:
    virtual void UpdateFields();
};

class ADialogFieldManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADialogFieldManager)

public:
    ADialogFieldManager();

private:
    /* 0x04 */ unsigned char m_unk04[0x10];
};

class ADialogLabelField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogLabelField)

public:
    ADialogLabelField();

private:
    /* 0x20 */ unsigned char m_unk20[0x10];

public:
    virtual bool Deserialise(const char* data, const PProperties* properties);
};

class ADialogCycleField : public ADialogLabelField
{
    TOSHI_DECLARE_CLASS(ADialogCycleField)

public:
    ADialogCycleField();

private:
    /* 0x30 */ unsigned char m_unk30[0x28];

public:
    virtual bool Deserialise(const char* data, const PProperties* properties);
};

class ADialogPictureField : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADialogPictureField)

public:
    ADialogPictureField();

private:
    /* 0x04 */ unsigned char m_unk04[0x48];
};

class ADialogSliderField : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADialogSliderField)

public:
    ADialogSliderField();

private:
    /* 0x04 */ unsigned char m_unk04[0x40];
};

class ADialogVisibleDinosField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogVisibleDinosField)

public:
    ADialogVisibleDinosField();

private:
    /* 0x20 */ unsigned char m_unk20[0x30];

public:
    virtual bool Deserialise(const char* data, const PProperties* properties);

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool a, bool b);
};

class ADialogVisitorFeedbackField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogVisitorFeedbackField)

public:
    ADialogVisitorFeedbackField();

private:
    /* 0x20 */ unsigned char m_unk20[4];

public:
    virtual bool Deserialise(const char* data, const PProperties* properties);
};

class ADinoSummaryDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(ADinoSummaryDialog)

public:
    ADinoSummaryDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x50];

protected:
    virtual void UpdateFields();

protected:
    void RefreshTable();

protected:
    static bool __stdcall OnSequencingCompleted(ADinoSummaryDialog*, ADNAManager*, ADNAManager::SequencingCompletedEvent*);
};

class ADinopediaBasicsDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADinopediaBasicsDialog)

public:
    ADinopediaBasicsDialog();

private:
    /* 0x04 */ unsigned char m_unk04[0xE8];

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;
};

class ADinopediaDiseasesDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaDiseasesDialog)

public:
    ADinopediaDiseasesDialog();

private:
    /* 0x70 */ unsigned char m_unk70[0x58];

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaDiseasesDialog();
};

class ADinopediaEnvironmentDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaEnvironmentDialog)

public:
    ADinopediaEnvironmentDialog();

private:
    /* 0x70 */ unsigned char m_unk70[0x58];

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaEnvironmentDialog();
};

class ADinopediaExperienceDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaExperienceDialog)

public:
    ADinopediaExperienceDialog();

private:
    /* 0x70 */ unsigned char m_unk70[0x58];

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaExperienceDialog();
};

class ADinopediaManagementDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADinopediaManagementDialog)

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    ADinopediaManagementDialog();

private:
    /* 0x04 */ unsigned char m_unk04[0xD4];
};

class ADinopediaPointsDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaPointsDialog)

public:
    virtual bool OnDeactivate();

public:
    ADinopediaPointsDialog();

private:
    /* 0x70 */ unsigned char m_unk70[0x2C];

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaPointsDialog();
};

class ADinopediaSecurityMeasuresDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaSecurityMeasuresDialog)

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    ADinopediaSecurityMeasuresDialog();

public:
    virtual ~ADinopediaSecurityMeasuresDialog();
};

class ADinopediaVisionDialog : public ADinopediaPointsDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaVisionDialog)

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    ADinopediaVisionDialog();

public:
    virtual ~ADinopediaVisionDialog();
};

class AEntertainmentSummaryDialog : public AStructureSummaryDialog
{
    TOSHI_DECLARE_CLASS(AEntertainmentSummaryDialog)

protected:
    virtual int GetNumColumns();

public:
    AEntertainmentSummaryDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x40];

public:
    virtual ~AEntertainmentSummaryDialog();
};

class AFossilHuntDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFossilHuntDialog)

public:
    AFossilHuntDialog();

private:
    /* 0x04 */ unsigned char m_unk04[0x104];

private:
    static bool __stdcall OnButtonBuyTeamAction(AFossilHuntDialog*, PGUIPushButton*, Toshi::TGUIActionEvent*);

protected:
    bool OnBuyTeam();

public:
    static class AFossilHuntGround* __stdcall GetCurrentGround();

private:
    static class AFossilHuntGround* ms_pCurrentGround;
};

class AFossilMarketDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AFossilMarketDialog)

public:
    AFossilMarketDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0xE4];

protected:
    virtual void UpdateFields();

public:
    virtual bool OnUpdate(float deltaTime);
};

class AHeadOfficeGameEventDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AHeadOfficeGameEventDialog)

public:
    AHeadOfficeGameEventDialog();

private:
    /* 0x04 */ unsigned char m_unk04[0x6C];
    /* 0x70 */ bool m_bShouldFadeIn;
    /* 0x71 */ unsigned char m_unk71[0x3];
    /* 0x74 */ float m_fFadeAlpha;
    /* 0x78 */ unsigned char m_unk78[0x80];

public:
    void SetShouldFadeIn(bool);
};

class AHeadOfficeMainDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(AHeadOfficeMainDialog)

public:
    AHeadOfficeMainDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x8];

protected:
    virtual void UpdateFields();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnActivate();

public:
    virtual bool OnUpdate(float deltaTime);

public:
    virtual ~AHeadOfficeMainDialog();
};

class AHeadOfficeObjectivesDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(AHeadOfficeObjectivesDialog)

public:
    AHeadOfficeObjectivesDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x28];

protected:
    virtual void UpdateFields();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);

protected:
    static bool __stdcall OnRowChange(AHeadOfficeObjectivesDialog*, PGUITableBox*, Toshi::PGUIRowChangeEvent*);
};

class AParkFinanceDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AParkFinanceDialog)

public:
    AParkFinanceDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x4];

protected:
    virtual void UpdateFields();

public:
    virtual bool OnUpdate(float deltaTime);

public:
    virtual ~AParkFinanceDialog();
};

class AParkGuestbookDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AParkGuestbookDialog)

public:
    AParkGuestbookDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x4];

public:
    virtual ~AParkGuestbookDialog();
};

class AParkSafetyDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AParkSafetyDialog)

public:
    AParkSafetyDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x4];

public:
    virtual ~AParkSafetyDialog();
};

class APhotoAlbumDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(APhotoAlbumDialog)

public:
    APhotoAlbumDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x84];
    /* 0xE4 */ int m_unkE4;

public:
    virtual bool Create();

private:
    static bool __stdcall OnSaveEvent(APhotoAlbumDialog*, PGUIButton*, Toshi::TGUIActionEvent*);

private:
    void ScheduleDeletion();
};

class APhotoAnalyserDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APhotoAnalyserDialog)

public:
    APhotoAnalyserDialog();

private:
    /* 0x04 */ unsigned char m_unk04[0x98];
};

class AResearchDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AResearchDialog)

public:
    AResearchDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0xA4];
    // name: caller (AResearchDialog::FindResearchCategory)
    /* 0x104 */ Toshi::TGUIWidget* m_apCategoryWidgets[7];
    /* 0x120 */ unsigned char m_unk120[0x38];

public:
    virtual bool OnUpdate(float deltaTime);

protected:
    AResearchManager::Category FindResearchCategory(Toshi::TGUIWidget* widget);
};

class ATutorialPopup : public AMessagePopup
{
    TOSHI_DECLARE_CLASS(ATutorialPopup)

public:
    ATutorialPopup();

private:
    /* 0xFC */ unsigned char m_unkFC[0x14];

public:
    virtual ~ATutorialPopup();
};

class AUnitBuildingDialog : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitBuildingDialog)

public:
    virtual bool OnActivate();

private:
    /* 0x04 */ unsigned char m_unk04[0x68];
    /* 0x6C */ bool m_bUnk6C;

private:
    /* 0x6D */ bool m_bUnk6D;

public:
    virtual bool OnDeactivate();
};

class AUnitRepairPopup : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitRepairPopup)

public:
    AUnitRepairPopup();

public:
    virtual ~AUnitRepairPopup();

protected:
    AUnitRepairPopup(const char* name);
};

class AUnitCleanPopup : public AUnitRepairPopup
{
    TOSHI_DECLARE_CLASS(AUnitCleanPopup)

public:
    AUnitCleanPopup();

public:
    virtual ~AUnitCleanPopup();
};

class AUnitDinosaurDebugDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitDinosaurDebugDialog)

public:
    AUnitDinosaurDebugDialog();

private:
    /* 0x04 */ unsigned char m_unk04[0x14C];
};

class AUnitDinosaurDialog : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitDinosaurDialog)

public:
    AUnitDinosaurDialog();

private:
    /* 0x6C */ unsigned char m_unk6C[0x68];

public:
    virtual ~AUnitDinosaurDialog();
};

class AUnitOrdersPopup : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitOrdersPopup)

public:
    AUnitOrdersPopup();

private:
    /* 0x04 */ unsigned char m_unk04[0x14C];

public:
    static bool __stdcall OnActionEvent(AUnitOrdersPopup*, PGUIButton*, Toshi::TGUIActionEvent*);

private:
    bool OnActionEvent(PGUIButton*, Toshi::TGUIActionEvent*);
};

class AUnitRangerDepotVaccineDialog : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitRangerDepotVaccineDialog)

public:
    AUnitRangerDepotVaccineDialog();

private:
    /* 0x6C */ unsigned char m_unk6C[0x40];

public:
    virtual ~AUnitRangerDepotVaccineDialog();
};



class AUnitStaffDialog : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitStaffDialog)

protected:
    virtual void UpdateFields();

public:
    AUnitStaffDialog(AUnitFactoryUnitType* unitType);
    AUnitStaffDialog(const char* name);
    virtual ~AUnitStaffDialog();
};

class AWeatherForecastPopup : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AWeatherForecastPopup)

public:
    AWeatherForecastPopup();

private:
    /* 0x60 */ unsigned char m_unk60[0x2C];

protected:
    virtual void UpdateFields();
};

class AWindowsControlsOptionsDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AWindowsControlsOptionsDialog)

public:
    AWindowsControlsOptionsDialog();

private:
    /* 0x04 */ unsigned char m_unk04[0xB4];
};

class AWindowsOptionsDialog : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AWindowsOptionsDialog)

public:
    AWindowsOptionsDialog();

private:
    /* 0x04 */ unsigned char m_unk04[0xB0];
};

class AWindowsScreenResDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AWindowsScreenResDialog)

public:
    AWindowsScreenResDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0x30];

public:
    virtual bool OnDeactivate();
};

class AWindowsSoundOptionsDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AWindowsSoundOptionsDialog)

public:
    AWindowsSoundOptionsDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0xD4];

protected:
    virtual void UpdateFields();

public:
    virtual bool OnUpdate(float deltaTime);
};

class AWindowsVideoOptionsDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AWindowsVideoOptionsDialog)

public:
    AWindowsVideoOptionsDialog();

private:
    /* 0x60 */ unsigned char m_unk60[0xB8];

protected:
    virtual void UpdateFields();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);

protected:
    static bool __stdcall OnSlider(AWindowsVideoOptionsDialog*, PGUISliderBar*, Toshi::TGUIValueChangeEvent*);

private:
    bool OnSlider(PGUISliderBar*, Toshi::TGUIValueChangeEvent*);

protected:
    static bool __stdcall OnAction(AWindowsVideoOptionsDialog*, PGUIButton*, Toshi::TGUIActionEvent*);

private:
    bool OnAction(PGUIButton*, Toshi::TGUIActionEvent*);

protected:
    static bool __stdcall OnSelection(AWindowsVideoOptionsDialog*, PGUIListBox*, Toshi::PGUIItemChangeEvent*);

private:
    bool OnSelection(PGUIListBox*, Toshi::PGUIItemChangeEvent*);
};

#endif
