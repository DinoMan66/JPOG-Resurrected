// ADialogClasses (SimJP.exe): the dialogs, popups and dialog fields. Only the class registration functions are decompiled so far; members and each
// direct base class (declared as Toshi::TObject, the root of every registered class) are not recovered yet.
#ifndef ADIALOGCLASSES_H
#define ADIALOGCLASSES_H
#include "TListenerList.h"
#include "AOptionLogic.h"
#include "PGUIRowData.h"
#include "TMap.h"
#include "AFeatureLock.h"
#include "TGUIWidgetAction.h"
#include "PGUIRowData.h"
#include "ADinopediaTextDialog.h"
#include "ADialogField.h"
#include "TLString.h"
#include "AStructureSummaryDialog.h"
#include "ADNAManager.h"
#include "AResearchManager.h"
#include "AMessagePopup.h"
#include "AStateClasses.h"
#include "AUnitDialog.h"
#include "AGameDialog.h"
#include "AFullScreenDialog.h"
#include "TObject.h"
#include "PGUIItemData.h"
#include "ADinopediaDialog.h"
#include "TGUIRolloverEvent.h"

class AUnitOrder;
class ADNAManager;
class AFossilHuntRegionMap;

class PGUIPushButton;
class PGUIToggleButton;
class PGUISliderBar;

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
class PGUIPushButton;

namespace Toshi
{
class TGUIValueChangeEvent;
class TGUIWidgetInputEvent;
}

class PGUISliderBar;

namespace Toshi
{
class TGUIWidget;
}

using Toshi::TClass;
using Toshi::TObject;

class ADNAInventoryDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(ADNAInventoryDialog)

public:
    ADNAInventoryDialog();
    virtual ~ADNAInventoryDialog();
    virtual bool OnActivate();
    virtual bool OnDeactivate();

protected:
    // An entry of the list of stored items
    class ItemListData : public PGUIItemData
    {
    public:
        ItemListData(int parameterCount, unsigned int state, ADNAItem* item)
            : PGUIItemData(parameterCount, state), m_pItem(item)
        {
        }

        /* 0x18 */ ADNAItem* m_pItem;
    };

    enum { NUM_QUEUE_ITEMS = 4 };

private:
    /* 0x68 */ PGUIListBox* m_pStoredItems;                 // names: caller (UpdateAll, RegenerateInventory)
    /* 0x6C */ Toshi::TGUIWidget* m_unk6C;                  // shown when nothing is stored
    /* 0x70 */ Toshi::TGUIWidget* m_pCurrentItemProgress;   // name: caller (the constructor finds "CurrentProgress")
    /* 0x74 */ Toshi::TGUIWidget* m_pCurrentItemName;       // names: caller (UpdateCurrentItem)
    /* 0x78 */ Toshi::TGUIWidget* m_pCurrentItemIcon;
    /* 0x7C */ Toshi::TGUIWidget** m_ppQueueIcons;          // name: caller (RegenerateQueue)
    /* 0x80 */ Toshi::TGUIWidget* m_pUnk80;                 // texts of the selected item
    /* 0x84 */ int m_unk84;
    /* 0x88 */ Toshi::TGUIWidget* m_pUnk88;
    /* 0x8C */ Toshi::TGUIWidget* m_pUnk8C;
    /* 0x90 */ Toshi::TGUIWidget* m_pUnk90;
    /* 0x94 */ Toshi::TGUIWidget* m_pUnk94;
    /* 0x98 */ Toshi::TGUIWidget* m_pItemType;              // name: caller (UpdateInfo sets the name of the type)
    /* 0x9C */ Toshi::TGUIWidget* m_pUnk9C;
    /* 0xA0 */ Toshi::TGUIWidget* m_pRating;                // names: caller (the constructor finds them by name)
    /* 0xA4 */ Toshi::TGUIWidget* m_pUnkA4;
    /* 0xA8 */ Toshi::TGUIWidget* m_pUnkA8;
    /* 0xAC */ Toshi::TGUIWidget* m_pUnkAC;
    /* 0xB0 */ int m_unkB0;
    /* 0xB4 */ int m_iSelectedUID;                          // -1 when nothing is selected
    /* 0xB8 */ ADNAItem* m_pSellItem;                       // the item that waits for the answer of the sell question
    /* 0xBC */ Toshi::TGUIWidgetAction* m_pUnkBC;
    /* 0xC0 */ Toshi::TGUIWidgetAction* m_pUnkC0;
    /* 0xC4 */ Toshi::TGUIWidgetAction* m_pUnkC4;
    /* 0xC8 */ bool m_unkC8;
    /* 0xC9 */ unsigned char m_unkC9[3];
    /* 0xCC */ Toshi::TListener<ADNAInventoryDialog, Toshi::TGUIScreen, Toshi::TGUIRolloverEvent> m_oRolloverListener;                    // names: caller (OnActivate connects the listeners)
    /* 0xE0 */ Toshi::TListener<ADNAInventoryDialog, PGUIListBox, Toshi::TGUIActionEvent> m_oItemSelectListener;
    /* 0xF4 */ Toshi::TListenerList<ADNAInventoryDialog, Toshi::TGUIWidget, Toshi::TGUIWidgetInputEvent> m_oQueueListeners;        // name: caller (constructor)
    /* 0x104 */ Toshi::TListener<ADNAInventoryDialog, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusChangeListener;
    /* 0x118 */ Toshi::TListener<ADNAInventoryDialog, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oItemChangeListener;
    /* 0x12C */ Toshi::TListener<ADNAInventoryDialog, ADNAManager, ADNAManager::AcquisitionEvent> m_oAcquisitionListener;
    /* 0x140 */ Toshi::TListener<ADNAInventoryDialog, ADNAManager, ADNAManager::SequencingCompletedEvent> m_oSequencingListener;
    /* 0x154 */ Toshi::TListener<ADNAInventoryDialog, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oSellConfirmListener;
    /* 0x168 */ Toshi::TListener<ADNAInventoryDialog, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oSequenceConfirmListener;

public:
    virtual bool OnUpdate(float deltaTime);

protected:

protected:
    void UpdateAll();

protected:
    static bool __stdcall OnSequencingCompleted(ADNAInventoryDialog*, ADNAManager*, ADNAManager::SequencingCompletedEvent*);
    static bool __stdcall OnSequenceItemConfirm(ADNAInventoryDialog* dialog, AMessagePopupState* popup,
                                                AMessagePopupState::ResponseEvent* event);

protected:
    static bool __stdcall OnNewAcqusitions(ADNAInventoryDialog *, ADNAManager *, ADNAManager::AcquisitionEvent *);

protected:
    static bool __stdcall OnRollover(ADNAInventoryDialog *, Toshi::TGUIScreen *, Toshi::TGUIRolloverEvent *);
    static bool __stdcall OnFocusChange(ADNAInventoryDialog *, Toshi::TGUIScreen *, Toshi::TGUIFocusChangeEvent *);
    static bool __stdcall OnItemSelect(ADNAInventoryDialog *, PGUIListBox *, Toshi::TGUIActionEvent *);

protected:
    ADNAItem * FindDNAItem(Toshi::TGUIWidget *);
    void UpdateInfo(ADNAItem *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

protected:
    void RegenerateQueue();
    void RegenerateInventory();
    void UpdateCurrentItem();
    static bool __stdcall OnQueueItemInput(ADNAInventoryDialog *, Toshi::TGUIWidget *, Toshi::TGUIWidgetInputEvent *);
    static bool __stdcall OnItemChange(ADNAInventoryDialog *, PGUIListBox *, Toshi::PGUIItemChangeEvent *);
    bool OnRemoveItem(Toshi::TGUIWidget *);
    bool OnSellItem(Toshi::TGUIWidget *);
    bool OnSequenceItem(Toshi::TGUIWidget *);
    bool OnMoveUpItem(Toshi::TGUIWidget *);
    static bool __stdcall OnSellItemConfirm(ADNAInventoryDialog *, AMessagePopupState *, AMessagePopupState::ResponseEvent *);
    ItemListData * MakeListItem(ADNAItem *);
};

class ADNAModificationDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(ADNAModificationDialog)

public:
    virtual ~ADNAModificationDialog();

public:
    ADNAModificationDialog();

protected:
    bool IsValidDinoType(int type) const;

private:
    /* 0x68 */ Toshi::TGUIWidget* m_pSpeciesButton;        // name: caller (EnableSliders: enabled while the sliders are not)
    /* 0x6C */ Toshi::TGUIWidget* m_pDescription;          // name: caller (OnFocusChange)
    /* 0x70 */ unsigned char m_unk70[0x4];
    static const ADinoInfo* m_pSpeciesInfo;
    static PGUISliderBar* m_pSliders[6];
    /* 0x74 */ Toshi::TListener<ADNAModificationDialog, Toshi::TGUIWidgetAction, Toshi::TGUIWidgetAction::Event> m_oAcceptListener;     // name: caller (OnAcceptChanges)
    /* 0x88 */ Toshi::TListener<ADNAModificationDialog, Toshi::TGUIWidgetAction, Toshi::TGUIWidgetAction::Event> m_oSpeciesListener;    // name: caller (OnSpeciesSelect)
    /* 0x9C */ Toshi::TListener<ADNAModificationDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_aoSliderListeners[6]; // name: caller (OnSpeciesChange)
    /* 0x114 */ Toshi::TListener<ADNAModificationDialog, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusListener;       // name: caller (OnFocusChange)
    /* 0x128 */ int m_iSpecies;                            // name: caller (SelectNextSpecies)

protected:
    virtual void UpdateFields();
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

protected:
    void EnableSliders(bool enable);
    void UpdateSliders();
    bool SelectNextSpecies();
    bool SelectPrevSpecies();
    static bool __stdcall OnSpeciesSelect(ADNAModificationDialog* dialog, Toshi::TGUIWidgetAction* action, Toshi::TGUIWidgetAction::Event* event);

protected:
    static bool __stdcall OnFocusChange(ADNAModificationDialog* dialog, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event);
};

class ADialogFieldManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADialogFieldManager)

public:
    ADialogFieldManager();
    virtual ~ADialogFieldManager();
    void AddParamTransformFunction(const Toshi::TPCString& name, ADialogField::ValueConverter function);
    ADialogField::ValueConverter FindParamTransformFunction(const Toshi::TPCString& name);

private:
    /* 0x04 */ Toshi::TMap<Toshi::TPCString, ADialogField::ValueConverter, Toshi::TComparator<Toshi::TPCString> > m_oTransformFunctions;

public:
    static void __stdcall TranslateDurationDescription(const PPropertyValue& value, PPropertyValue& result);
    static void __stdcall TranslateFrequencyDescription(const PPropertyValue& value, PPropertyValue& result);
    static void __stdcall TranslateScale100(const PPropertyValue& value, PPropertyValue& result);
    static void __stdcall TranslateNegate(const PPropertyValue& value, PPropertyValue& result);
    static void __stdcall TranslateFloatToInt(const PPropertyValue& value, PPropertyValue& result);
};

class ADialogLabelField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogLabelField)

public:
    ADialogLabelField();
    ADialogLabelField(const char* name);
    ADialogLabelField(const char* name, ValueConverter converter);
    ADialogLabelField(const char* name, int* textIds, int count);
    ADialogLabelField(const char* name, int formatId);
    ADialogLabelField(const char* name, Toshi::TLString format);
    ADialogLabelField(const char* name, const unsigned short* format);
    ADialogLabelField(const char* name, const unsigned short* format, ValueConverter converter);
    virtual ~ADialogLabelField();
    virtual bool Deserialise(const char* data, const PProperties* properties);
    virtual void Connect(AGameDialog* dialog);

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);

    /* 0x20 */ Toshi::TGUIWidget* m_pWidget;
    /* 0x24 */ Toshi::TLString* m_pTexts;       // name: guess (one text for every value)
    /* 0x28 */ int m_iNumTexts;
    /* 0x2C */ Toshi::TLString m_oFormat;       // name: caller ("FieldFormat_Money")
};

class ADialogCycleField : public ADialogLabelField
{
    TOSHI_DECLARE_CLASS(ADialogCycleField)

public:
    ADialogCycleField();
    ADialogCycleField(const char* name);
    ADialogCycleField(const char* name, ValueConverter converter);
    ADialogCycleField(const char* name, int* textIds, int count);
    ADialogCycleField(const char* name, const unsigned short* format);
    ADialogCycleField(const char* name, int formatId);
    virtual ~ADialogCycleField();
    static bool __stdcall OnInputEvent(ADialogCycleField* field, Toshi::TGUIWidget* widget, Toshi::TGUIWidgetInputEvent* event);
    static bool __stdcall OnValueChange(ADialogCycleField* field, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event);
    virtual bool Deserialise(const char* data, const PProperties* properties);
    virtual void Connect(AGameDialog* dialog);

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);

private:
    /* 0x30 */ Toshi::TListener<ADialogCycleField, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oSliderListener;
    /* 0x44 */ Toshi::TListener<ADialogCycleField, Toshi::TGUIWidget, Toshi::TGUIWidgetInputEvent> m_oInputListener;
};

class ADialogPictureField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogPictureField)

public:
    ADialogPictureField();
    ADialogPictureField(const char* name);
    virtual ~ADialogPictureField();
    void AddPicture(const char* name);
    virtual bool Deserialise(const char* name, const PProperties* properties);
    virtual void Connect(AGameDialog* dialog);

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);

private:
    void SetPicture(const Toshi::TPCString& name);

    /* 0x20 */ Toshi::TGUIWidget* m_pWidget;
    /* 0x24 */ int m_iPicture;                  // the picture that is shown; -1 for none
    /* 0x28 */ int m_iNumPictures;
    /* 0x2C */ Toshi::TPCString m_aPictures[8];
};

class ADialogSliderField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogSliderField)

public:
    ADialogSliderField();
    ADialogSliderField(const char* name, float minimum, float maximum, float step, ValueConverter converter);
    virtual ~ADialogSliderField();
    virtual bool Deserialise(const char* name, const PProperties* properties);
    virtual void Connect(AGameDialog* dialog);

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);
    static bool __stdcall OnSliderChange(ADialogSliderField* field, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event);

private:
    /* 0x20 */ Toshi::TListener<ADialogSliderField, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oSliderListener;
    /* 0x34 */ PGUISliderBar* m_pSlider;
    /* 0x38 */ float m_fMinimum;                // names: string ("minval", "maxval", "step")
    /* 0x3C */ float m_fMaximum;
    /* 0x40 */ float m_fStep;
};

class ADialogVisibleDinosField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogVisibleDinosField)

public:
    ADialogVisibleDinosField();
    virtual ~ADialogVisibleDinosField();

private:
    // One species that can be seen from the building
    struct Row
    {
        /* 0x00 */ Toshi::TGUIWidget* m_pDinoIcon;          // names: strings (DinoIcon1, SpeciesCount1, DinoCount1)
        /* 0x04 */ Toshi::TGUIWidget* m_pSpeciesCount;
        /* 0x08 */ Toshi::TGUIWidget* m_pDinoCount;
    };

    /* 0x20 */ Row m_aRows[4];

    // virtual functions in the original vtable order
public:
    virtual bool Deserialise(const char* data, const PProperties* properties);
    virtual void Connect(AGameDialog *);
    virtual void Update(AUnit *);
protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool a, bool b);
};

class ADialogVisitorFeedbackField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogVisitorFeedbackField)

public:
    ADialogVisitorFeedbackField();
    virtual ~ADialogVisitorFeedbackField();

private:
    /* 0x20 */ Toshi::TGUIWidget* m_pWidget;     // name: caller (Connect finds it by name)

protected:
    static Toshi::TGUITextureSection* ms_pFeedbackIcon[];

public:
    virtual bool Deserialise(const char* data, const PProperties* properties);
public:
    virtual void Connect(AGameDialog *);

protected:
    virtual void UpdateImpl(PPropertyValue const &, bool, bool);
};

class ADinoSummaryDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(ADinoSummaryDialog)

public:
    ADinoSummaryDialog();

    virtual ~ADinoSummaryDialog();
    virtual bool OnActivate();
    virtual bool OnDeactivate();
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);

private:
    // One row of the table: a species.   name: guess
    class RowData : public PGUIRowData
    {
    public:
        RowData(int numColumns, const ADinoInfo* dinoInfo) : PGUIRowData(numColumns, ms_aiParameterCounts, 5), m_pDinoInfo(dinoInfo) {}

        static const int ms_aiParameterCounts[];

        /* 0x1C */ const ADinoInfo* m_pDinoInfo;
    };

    /* 0x64 */ PGUITableBox* m_pTable;
    /* 0x68 */ Toshi::TGUIWidgetAction* m_pInfoAction;
    /* 0x6C */ Toshi::TGUIWidgetAction* m_pGotoAction;
    /* 0x70 */ int m_unk70;
    /* 0x74 */ Toshi::TListener<ADinoSummaryDialog, PGUITableBox, Toshi::PGUIRowChangeEvent> m_oRowChangeListener;
    /* 0x88 */ Toshi::TListener<ADinoSummaryDialog, PGUITableBox, Toshi::PGUIRowSelectEvent> m_oRowSelectListener;
    /* 0x9C */ Toshi::TListener<ADinoSummaryDialog, ADNAManager, ADNAManager::SequencingCompletedEvent> m_oSequencingListener;

protected:
    virtual void UpdateFields();

protected:
    bool OnGotoAction();
    bool OnInfoAction();
    static bool __stdcall OnRowChange(ADinoSummaryDialog* dialog, PGUITableBox* table, Toshi::PGUIRowChangeEvent* event);
    static bool __stdcall OnRowSelect(ADinoSummaryDialog* dialog, PGUITableBox* table, Toshi::PGUIRowSelectEvent* event);
    void RefreshTable();

protected:
    static bool __stdcall OnSequencingCompleted(ADinoSummaryDialog*, ADNAManager*, ADNAManager::SequencingCompletedEvent*);

public:
    void SelectSpecies(ADinoInfo const *);
};

class ADinopediaBasicsDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaBasicsDialog)

public:
    ADinopediaBasicsDialog();

    virtual ~ADinopediaBasicsDialog();
    static bool __stdcall OnPopularityAction(ADinopediaBasicsDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnErasAction(ADinopediaBasicsDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnSizeAction(ADinopediaBasicsDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnDietAction(ADinopediaBasicsDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnDNAAction(ADinopediaBasicsDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnCompanionsAction(ADinopediaBasicsDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);

private:
    /* 0x74 */ Toshi::TListener<ADinopediaBasicsDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oPopularityListener;
    /* 0x88 */ Toshi::TListener<ADinopediaBasicsDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oErasListener;
    /* 0x9C */ Toshi::TListener<ADinopediaBasicsDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oSizeListener;
    /* 0xB0 */ Toshi::TListener<ADinopediaBasicsDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oDietListener;
    /* 0xC4 */ Toshi::TListener<ADinopediaBasicsDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oDNAListener;
    /* 0xD8 */ Toshi::TListener<ADinopediaBasicsDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oCompanionsListener;

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();
};

class ADinopediaDiseasesDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaDiseasesDialog)

public:
    ADinopediaDiseasesDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaDiseasesDialog();
public:
    virtual void UpdatePage();
};

class ADinopediaEnvironmentDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaEnvironmentDialog)

public:
    ADinopediaEnvironmentDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaEnvironmentDialog();
public:
    virtual void UpdatePage();
};

class ADinopediaExperienceDialog : public ADinopediaTextDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaExperienceDialog)

public:
    ADinopediaExperienceDialog();

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaExperienceDialog();
public:
    virtual void UpdatePage();
};

class ADinopediaManagementDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaManagementDialog)

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    ADinopediaManagementDialog();

    virtual ~ADinopediaManagementDialog();
    static bool __stdcall OnVisionAction(ADinopediaManagementDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnVisitorAction(ADinopediaManagementDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnExperienceAction(ADinopediaManagementDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnEnvironmentAction(ADinopediaManagementDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnSecurityAction(ADinopediaManagementDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);

private:
    /* 0x74 */ Toshi::TListener<ADinopediaManagementDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oVisionListener;
    /* 0x88 */ Toshi::TListener<ADinopediaManagementDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oVisitorListener;
    /* 0x9C */ Toshi::TListener<ADinopediaManagementDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oExperienceListener;
    /* 0xB0 */ Toshi::TListener<ADinopediaManagementDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oEnvironmentListener;
    /* 0xC4 */ Toshi::TListener<ADinopediaManagementDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oSecurityListener;
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();
};

class ADinopediaPointsDialog : public ADinopediaDialog
{
    TOSHI_DECLARE_CLASS(ADinopediaPointsDialog)

public:
    virtual bool OnDeactivate();

public:
    ADinopediaPointsDialog();
    ADinopediaPointsDialog(const char* name);

protected:
    /* 0x74 */ Toshi::TGUIWidget* m_pHeading;                   // names: string (the names of the widgets)
    /* 0x78 */ Toshi::TGUIWidget* m_pIntroText;
    /* 0x7C */ Toshi::TGUIWidget* m_apPoints[4];
    /* 0x8C */ Toshi::TGUIWidget* m_apPointTexts[4];

public:
    virtual ADinopediaDialog::DINOPEDIA_TYPE GetType() const;

public:
    virtual ~ADinopediaPointsDialog();
public:
    virtual bool OnActivate();

public:
    virtual void UpdatePage();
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
public:
    virtual void UpdatePage();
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
public:
    virtual void UpdatePage();
};

class AEntertainmentSummaryDialog : public AStructureSummaryDialog
{
    TOSHI_DECLARE_CLASS(AEntertainmentSummaryDialog)

protected:
    virtual int GetNumColumns();

public:
    AEntertainmentSummaryDialog();

public:
    virtual ~AEntertainmentSummaryDialog();
protected:
    virtual bool ShowBuilding(AUnitBuilding *);

protected:
    virtual void SetRowData(AUnitBuilding *, PPropertyValue **);
};

class AFossilHuntDigSite;

class AFossilHuntDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(AFossilHuntDialog)

public:
    AFossilHuntDialog();
    virtual ~AFossilHuntDialog();
    void SelectDigSite(AFossilHuntDigSite* digSite);
    void OnMapFocusChange(AFossilHuntRegionMap* map);

private:
    /* 0x68 */ AFossilHuntRegionMap* m_pWorldMap;        // names: caller (OnButtonBackAction)
    /* 0x6C */ AFossilHuntRegionMap* m_pGroundMap;
    // names: string (the child widgets the constructor finds by name)
    /* 0x70 */ Toshi::TGUIWidget* m_pTeamsBar;
    /* 0x74 */ Toshi::TGUIWidget* m_pTeamsPanel;
    /* 0x78 */ Toshi::TGUIWidget* m_pUnlockedSitesLabel;
    /* 0x7C */ Toshi::TGUIWidget* m_unk7C;                  // "UnlockedSites"
    /* 0x80 */ Toshi::TGUIWidget* m_pProgress;
    /* 0x84 */ Toshi::TGUIWidget* m_unk84;                  // "Location"; its first parameter is the page that ProcessCommand opens
    /* 0x88 */ Toshi::TGUIWidget* m_pQuality;
    /* 0x8C */ Toshi::TGUIWidget* m_pPeriod;
    /* 0x90 */ Toshi::TGUIWidget* m_unk90;                  // "Teams"
    /* 0x94 */ Toshi::TGUIWidget* m_pButtonBuyTeam;
    /* 0x98 */ Toshi::TListener<AFossilHuntDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oUnk98;     // not seen connected, types are a guess
    /* 0xAC */ Toshi::TListener<AFossilHuntDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oUnkAC;
    /* 0xC0 */ Toshi::TListener<AFossilHuntDialog, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oResponseListener;    // name: caller (OnBuyTeam)
    /* 0xD4 */ Toshi::TListener<AFossilHuntDialog, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oUnkD4;
    /* 0xE8 */ Toshi::TListener<AFossilHuntDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oBuyTeamListener;    // name: caller (the constructor)
    /* 0xFC */ Toshi::TGUIWidgetAction* m_pUnkFC;            // its label and state follow whether the site can be chosen (OnActivate)
    /* 0x100 */ Toshi::TGUIWidgetAction* m_pUnk100;         // the action the constructor adds to the world map
    /* 0x104 */ int m_iAmbientSound;                        // name: guess (OnDeactivate stops it)

private:
    static bool __stdcall OnButtonBuyTeamAction(AFossilHuntDialog*, PGUIPushButton*, Toshi::TGUIActionEvent*);

protected:
    bool OnBuyTeam();
    bool OnZoomGroundMap();
    bool OnZoomWorldMap();
    static void __stdcall GetCostForNextTeam(int& cost, bool& isAvailable);

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) static class AFossilHuntGround* __stdcall GetCurrentGround()
    {
        return sm_pCurrentGround;
    }

private:
    static class AFossilHuntGround* sm_pCurrentGround;
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float);

protected:
    virtual void UpdateFields();

public:
    void SelectHuntingGround(AFossilHuntGround *);

private:
    void SetInfoForHuntingGround(AFossilHuntGround *);

private:
    static bool __stdcall OnButtonBackAction(AFossilHuntDialog *, PGUIPushButton *, Toshi::TGUIActionEvent *);
    static bool __stdcall OnUnlockGroundResponse(AFossilHuntDialog* dialog, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event);
    static bool __stdcall OnBuyTeamResponse(AFossilHuntDialog* dialog, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event);
    static bool __stdcall OnUnlockGroundDisallowedResponse(AFossilHuntDialog *, AMessagePopupState *, AMessagePopupState::ResponseEvent *);
};

class AFossilMarketDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(AFossilMarketDialog)

public:
    AFossilMarketDialog();
    virtual ~AFossilMarketDialog();

protected:
    // An entry of the list of items for sale
    class ItemListData : public PGUIItemData
    {
    public:
        ItemListData(int parameterCount, unsigned int state, ADNAItem* item)
            : PGUIItemData(parameterCount, state), m_pItem(item)
        {
        }

        /* 0x18 */ ADNAItem* m_pItem;
    };

private:
    /* 0x68 */ PGUIListBox* m_pMarketItems;                 // names: caller (RegenerateInventory)
    /* 0x6C */ Toshi::TGUIWidget* m_unk6C;                  // shown when nothing is for sale
    /* 0x70 */ Toshi::TGUIWidget* m_pUnk70;                // texts and pictures of the selected item
    /* 0x74 */ int m_unk74;
    /* 0x78 */ Toshi::TGUIWidget* m_pUnk78;
    /* 0x7C */ Toshi::TGUIWidget* m_pUnk7C;
    /* 0x80 */ Toshi::TGUIWidget* m_pUnk80;
    /* 0x84 */ Toshi::TGUIWidget* m_pUnk84;
    /* 0x88 */ Toshi::TGUIWidget* m_pItemType;              // name: caller (ProcessCommand opens the dinopedia with its text)
    /* 0x8C */ Toshi::TGUIWidget* m_pUnk8C;
    /* 0x90 */ Toshi::TGUIWidget* m_pRating;                // names: caller (the constructor finds them by name)
    /* 0x94 */ Toshi::TGUIWidget* m_pUnk94;
    /* 0x98 */ Toshi::TGUIWidget* m_pUnk98;
    /* 0x9C */ Toshi::TGUIWidget* m_pUnk9C;
    /* 0xA0 */ Toshi::TGUITextureSection* m_pAmberPicture;   // "Fossil_Amber_1"; name: caller (the constructor)
    /* 0xA4 */ Toshi::TGUITextureSection* m_pUnkA4;          // also "Fossil_Amber_1"
    /* 0xA8 */ int m_iSelectedUID;                          // -1 when nothing is selected
    /* 0xAC */ ADNAItem* m_pBuyItem;                        // the item that waits for the answer of the buy question
    /* 0xB0 */ Toshi::TGUIWidgetAction* m_pUnkB0;
    /* 0xB4 */ Toshi::TGUIWidgetAction* m_pBuyAction;       // name: caller (OnFocusChange)
    // names: the handlers that OnActivate connects
    /* 0xB8 */ Toshi::TListener<AFossilMarketDialog, PGUIListBox, Toshi::TGUIActionEvent> m_oItemSelectListener;
    /* 0xCC */ Toshi::TListener<AFossilMarketDialog, PGUIListBox, Toshi::TGUIActionEvent> m_oUnkCC;                  // never connected, its type is not known
    /* 0xE0 */ Toshi::TListener<AFossilMarketDialog, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusChangeListener;
    /* 0xF4 */ Toshi::TListener<AFossilMarketDialog, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oItemChangeListener;    // name: caller (the constructor connects it)
    /* 0x108 */ Toshi::TListener<AFossilMarketDialog, ADNAManager, ADNAManager::MarketUpdateEvent> m_oMarketUpdateListener;
    /* 0x11C */ Toshi::TListener<AFossilMarketDialog, ADNAManager, ADNAManager::SequencingCompletedEvent> m_oSequencingListener;
    /* 0x130 */ Toshi::TListener<AFossilMarketDialog, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oBuyConfirmListener;    // name: caller (OnBuyItem)

protected:
    virtual void UpdateFields();

public:
    virtual bool OnActivate();
    virtual bool OnDeactivate();
    virtual bool OnUpdate(float deltaTime);

protected:
    void RegenerateInventory();
    void UpdateInfo(ADNAItem *);
    ADNAItem * FindDNAItem(Toshi::TGUIWidget *);

protected:
    static bool __stdcall OnSequencingCompleted(AFossilMarketDialog *, ADNAManager *, ADNAManager::SequencingCompletedEvent *);
    static bool __stdcall OnMarketUpdate(AFossilMarketDialog *, ADNAManager *, ADNAManager::MarketUpdateEvent *);
    static bool __stdcall OnItemSelect(AFossilMarketDialog *, PGUIListBox *, Toshi::TGUIActionEvent *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

protected:
    static bool __stdcall OnItemChange(AFossilMarketDialog *, PGUIListBox *, Toshi::PGUIItemChangeEvent *);
    bool OnBuyItem(Toshi::TGUIWidget *);
    static bool __stdcall OnBuyItemConfirm(AFossilMarketDialog *, AMessagePopupState *, AMessagePopupState::ResponseEvent *);
    ItemListData * MakeListItem(ADNAItem *);

protected:
    static bool __stdcall OnFocusChange(AFossilMarketDialog*, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent*);
};

class AHeadOfficeGameEventDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(AHeadOfficeGameEventDialog)

public:
    enum EventType { };

    AHeadOfficeGameEventDialog();
    virtual ~AHeadOfficeGameEventDialog();

private:
    /* 0x68 */ int m_iSoundChannel;              // names: caller (ActivateSoundEvent)
    /* 0x6C */ EventType m_eEventType;
    /* 0x70 */ bool m_bShouldFadeIn;
    /* 0x71 */ unsigned char m_unk71[0x3];
    /* 0x74 */ float m_fFadeAlpha;
    /* 0x78 */ AFeatureLock m_oFeatureLock;
    /* 0x80 */ Toshi::TListener<AHeadOfficeGameEventDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oOKListener;           // names: caller (SetupWinUIButtons)
    /* 0x94 */ Toshi::TListener<AHeadOfficeGameEventDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oLeaveListener;
    /* 0xA8 */ Toshi::TListener<AHeadOfficeGameEventDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oSaveListener;
    /* 0xBC */ Toshi::TListener<AHeadOfficeGameEventDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oContinueListener;
    /* 0xD0 */ Toshi::TListener<AHeadOfficeGameEventDialog, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oResponseListener;
    /* 0xE4 */ Toshi::TListener<AHeadOfficeGameEventDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oUnkE4Listener;

public:
    void SetShouldFadeIn(bool);
    void SetEventType(const EventType& type);
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

private:
    void SetHeadingText(int const &);
    void SetDialogText(int const &);
    static bool __stdcall OnOKAction(AHeadOfficeGameEventDialog *, PGUIPushButton *, Toshi::TGUIActionEvent *);
    static bool __stdcall OnContinueAction(AHeadOfficeGameEventDialog *, PGUIPushButton *, Toshi::TGUIActionEvent *);
    static bool __stdcall OnSaveAction(AHeadOfficeGameEventDialog *, PGUIPushButton *, Toshi::TGUIActionEvent *);
    void SetDialogText(Toshi::TLString const &);
    void SetFace(const Toshi::TCString& name);

public:
    static void __stdcall FadeInEvent(EventType);

public:
    void ActivateSoundEvent();

public:
    void SetupWinUIButtons();

private:
    static bool __stdcall OnLeaveAction(AHeadOfficeGameEventDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event);

private:
    static bool __stdcall OnLeaveActionResponse(AHeadOfficeGameEventDialog*, AMessagePopupState*, AMessagePopupState::ResponseEvent*);
};

class AHeadOfficeMainDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(AHeadOfficeMainDialog)

public:
    AHeadOfficeMainDialog();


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

    // One row of the table: an objective. Not exported.
    class RowData : public PGUIRowData
    {
    public:
        RowData(int objective) : PGUIRowData(2, ms_aiParameterCounts, 5), m_iObjective(objective) {}

    private:
        static const int ms_aiParameterCounts[2];

        /* 0x1C */ int m_iObjective;
    };

public:
    AHeadOfficeObjectivesDialog();
    virtual ~AHeadOfficeObjectivesDialog();

    /* 0x68 */ PGUITableBox* m_pTable;        // name: guess (OnRowChange)
    /* 0x6C */ Toshi::TGUITextureSection* m_pCompleteTexture;       // names: caller (RegenerateObjectives)
    /* 0x70 */ Toshi::TGUITextureSection* m_pIncompleteTexture;
    /* 0x74 */ Toshi::TListener<AHeadOfficeObjectivesDialog, PGUITableBox, Toshi::PGUIRowChangeEvent> m_oRowChangeListener;

protected:
    virtual void UpdateFields();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);

protected:
    static bool __stdcall OnRowChange(AHeadOfficeObjectivesDialog*, PGUITableBox*, Toshi::PGUIRowChangeEvent*);
public:
    virtual bool OnActivate();

protected:
    void RegenerateObjectives();
};

class AParkFinanceDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AParkFinanceDialog)

public:
    AParkFinanceDialog();


protected:
    virtual void UpdateFields();

public:
    virtual bool OnUpdate(float deltaTime);

public:
    virtual ~AParkFinanceDialog();
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();
};

class AParkGuestbookDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AParkGuestbookDialog)

public:
    AParkGuestbookDialog();


public:
    virtual ~AParkGuestbookDialog();
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();
};

class AParkSafetyDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AParkSafetyDialog)

public:
    AParkSafetyDialog();


public:
    virtual ~AParkSafetyDialog();
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();
};

class APhotoAlbumDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(APhotoAlbumDialog)

public:
    virtual ~APhotoAlbumDialog();

public:
    APhotoAlbumDialog();
    void AttachPhotoAlbum(APhotoAlbum* photoAlbum);

private:
protected:
    static Toshi::TGUITextureSection* sm_pPhotoTextureSection;
    static Toshi::TGUITextureSection* sm_pEmptyTextureSection;

private:

    /* 0x64 */ int m_unk64;
    /* 0x68 */ int m_unk68;
    /* 0x6C */ int m_unk6C;
    /* 0x70 */ APhotoAlbum* m_pPhotoAlbum;          // name: caller (OnUpdate runs its scheduled deletions)
    /* 0x74 */ Toshi::TGUIWidget* m_pPhotoIcon;                 // name: string "PhotoTextureIcon" (constructor)
    /* 0x78 */ Toshi::TGUIWidget* m_pLabel;             // name: guess (the destructor clears its text)
    /* 0x7C */ int m_unk7C;
    /* 0x80 */ Toshi::TListener<APhotoAlbumDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oSliderListener;    // name: caller (OnPhotoSliderEvent)
    /* 0x94 */ Toshi::TListener<APhotoAlbumDialog, PGUIButton, Toshi::TGUIActionEvent> m_oDeleteListener;       // name: caller (OnDeletePhotoEvent)
    /* 0xA8 */ Toshi::TListener<APhotoAlbumDialog, PGUIButton, Toshi::TGUIActionEvent> m_oResetListener;        // name: caller (OnResetEvent)
    /* 0xBC */ Toshi::TListener<APhotoAlbumDialog, PGUIButton, Toshi::TGUIActionEvent> m_oListenerBC;
    /* 0xD0 */ Toshi::TListener<APhotoAlbumDialog, PGUIButton, Toshi::TGUIActionEvent> m_oListenerD0;
    /* 0xE4 */ int m_unkE4;

public:
    virtual bool Create();

private:
    static bool __stdcall OnSaveEvent(APhotoAlbumDialog*, PGUIButton*, Toshi::TGUIActionEvent*);

private:
    void ScheduleDeletion();
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float);

private:
    void SetPhotoPriceLabel(int price);

private:
    void PointTextureSectionToPhotoTexture(const short& textureID);

private:
    static bool __stdcall OnToggleSaveEvent(APhotoAlbumDialog*, PGUIButton*, Toshi::TGUIActionEvent*);
};

class APhotoAnalyserDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(APhotoAnalyserDialog)

public:
    virtual ~APhotoAnalyserDialog();
    APhotoAnalyserDialog();

private:
    // Thrown when the dialog goes away
    struct DeactivateEvent
    {
    };

    /* 0x64 */ Toshi::TEmitter<APhotoAnalyserDialog, DeactivateEvent> m_oDeactivateEmitter;   // name: caller (OnDeactivate)
    /* 0x70 */ APhotoAlbum* m_pPhotoAlbum;
    /* 0x74 */ Toshi::TListener<APhotoAnalyserDialog, PGUIButton, Toshi::TGUIActionEvent> m_oAlbumListener;
    /* 0x88 */ Toshi::TListener<APhotoAnalyserDialog, PGUIButton, Toshi::TGUIActionEvent> m_oCloseListener;
public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

    // virtual functions in the original vtable order
protected:
    virtual bool Init();

public:
    static bool __stdcall OnOKButton(APhotoAnalyserDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event);

public:
    static bool __stdcall OnAlbumButton(APhotoAnalyserDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event);
};

class AResearchDialog : public AFullScreenDialog
{
    TOSHI_DECLARE_CLASS(AResearchDialog)

public:
    AResearchDialog();

private:
    // One line of the item list.   name: guess
    class ListItem : public PGUIItemData
    {
    public:
        ListItem(int parameterCount, unsigned int state, AResearchItem* item)
            : PGUIItemData(parameterCount, state), m_pResearchItem(item)
        {
        }

        /* 0x18 */ AResearchItem* m_pResearchItem;
    };

    /* 0x68 */ Toshi::TListener<AResearchDialog, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusListener;
    /* 0x7C */ Toshi::TListener<AResearchDialog, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oRowListener;       // names: caller (constructor)
    /* 0x90 */ Toshi::TListener<AResearchDialog, PGUIListBox, Toshi::TGUIActionEvent> m_oItemListener;
    /* 0xA4 */ Toshi::TListenerList<AResearchDialog, PGUIButton, Toshi::TGUIActionEvent> m_oGroupListeners;     // name: caller (constructor)
    /* 0xB4 */ Toshi::TListener<AResearchDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oTeamSizeListener;
    /* 0xC8 */ Toshi::TListener<AResearchDialog, AResearchManager, AResearchManager::ResearchCompletionEvent> m_oCompletionListener;
    /* 0xDC */ Toshi::TListener<AResearchDialog, AResearchManager, AResearchManager::NewResearchAvailableEvent> m_oNewResearchListener;
    /* 0xF0 */ Toshi::TListener<AResearchDialog, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oChangeResearchListener;     // name: function (OnItemSelect)
    // name: caller (AResearchDialog::FindResearchCategory)
    /* 0x104 */ Toshi::TGUIWidget* m_apCategoryWidgets[7];
    /* 0x120 */ int m_unk120;
    /* 0x124 */ int m_unk124;
    /* 0x128 */ int m_unk128;
    /* 0x12C */ int m_unk12C;
    /* 0x130 */ PGUIListBox* m_pItemList;             // name: caller (UpdateAvailableList fills it)
    /* 0x134 */ unsigned char m_unk134[0x4];
    /* 0x138 */ Toshi::TGUIWidget* m_unk138;
    /* 0x13C */ Toshi::TGUIWidget* m_unk13C;
    /* 0x140 */ Toshi::TGUIWidget* m_pItemInfo;           // names: caller (UpdateInfo shows one of the two)
    /* 0x144 */ Toshi::TGUIWidget* m_pCategoryHelp;
    /* 0x148 */ bool m_bListFocused;                  // name: caller (OnGroupSelect)
    /* 0x149 */ unsigned char m_unk149[3];
    /* 0x14C */ Toshi::TGUITextureSection* m_pDefaultIcon;      // name: caller (MakeListItem shows it for an item without a picture)
    /* 0x150 */ AResearchManager::Category m_eCategory;
    /* 0x154 */ AResearchItem* m_pChosenItem;            // name: caller (OnChangeResearchResponse starts it)

public:
    virtual ~AResearchDialog();
    virtual bool OnActivate();
    virtual bool OnDeactivate();
    virtual bool OnUpdate(float deltaTime);
    static bool __stdcall OnFocusChange(AResearchDialog* dialog, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event);
    static bool __stdcall OnGroupSelect(AResearchDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnRowChange(AResearchDialog* dialog, PGUIListBox* list, Toshi::PGUIItemChangeEvent* event);
    static bool __stdcall OnResearchCompleted(AResearchDialog* dialog, AResearchManager* manager, AResearchManager::ResearchCompletionEvent* event);

protected:
    AResearchManager::Category FindResearchCategory(Toshi::TGUIWidget* widget);

protected:
    void StartResearch(AResearchItem *);
    PGUIItemData* MakeListItem(AResearchItem* item);
    void UpdateAvailableList(AResearchManager::Category);
    void UpdateInfo(AResearchManager::Category);
    void UpdateInfo(AResearchItem *);

public:
    static bool __stdcall OnItemSelect(AResearchDialog* dialog, PGUIListBox* listBox, Toshi::TGUIActionEvent* event);

protected:
    static bool __stdcall OnChangeResearchResponse(AResearchDialog *, AMessagePopupState *, AMessagePopupState::ResponseEvent *);

public:
    static bool __stdcall OnNewResearchAvailable(AResearchDialog *, AResearchManager *, AResearchManager::NewResearchAvailableEvent *);
    static bool __stdcall OnTeamSizeChange(AResearchDialog *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);
    void GotoCategory(AResearchManager::Category);
};

class ATutorialPopup : public AMessagePopup
{
    TOSHI_DECLARE_CLASS(ATutorialPopup)

public:
    void SetVictoryPanelEnabled(const bool& enabled, const bool& victory);
    ATutorialPopup();
    void SetFace(const Toshi::TCString& name);
    void SetHelperIcons(const Toshi::TPCString& first, const Toshi::TPCString& second, const Toshi::TPCString& third);

private:
    /* 0xFC */ Toshi::TGUIWidget* m_apHelperIcons[3];      // names: caller (SetHelperIcons)
    /* 0x108 */ Toshi::TGUIWidget* m_apHelperFrames[2];

public:
    virtual ~ATutorialPopup();
    virtual bool OnDeactivate();
};

class AUnitBuildingDialog : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitBuildingDialog)

public:
    virtual bool OnActivate();

private:
    /* 0x6C */ bool m_bUnk6C;
    /* 0x6D */ bool m_bUnk6D;
    /* 0x70 */ int m_unk70;
    /* 0x74 */ Toshi::TListener<AUnitBuildingDialog, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oMaintenanceListener;

public:
    AUnitBuildingDialog(const char* name);
    AUnitBuildingDialog(AUnitFactoryUnitType* unitType);
    virtual ~AUnitBuildingDialog();

public:
    virtual bool OnDeactivate();
public:
    virtual bool Create();

public:
    virtual bool OnUpdate(float);

public:
    virtual void AttachUnit(Toshi::TManagedPtr<AUnitProxy>);

public:
    void ShowMaintenancePopup(bool);

private:
    void GetBuildingHealth(AUnitBuilding *, int &, int &);

private:
    static bool __stdcall OnMaintenancePopupResponse(AUnitBuildingDialog* dialog, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event);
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

class AUnitDinosaurDebugDialog : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitDinosaurDebugDialog)

public:
    AUnitDinosaurDebugDialog();

    virtual ~AUnitDinosaurDebugDialog();

private:
    /* 0x6C */ unsigned char m_unk6C[0x30];
    /* 0x9C */ Toshi::TListener<AUnitDinosaurDebugDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oHealthListener;
    /* 0xB0 */ Toshi::TListener<AUnitDinosaurDebugDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oEnergyListener;
    /* 0xC4 */ Toshi::TListener<AUnitDinosaurDebugDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oHungerListener;
    /* 0xD8 */ Toshi::TListener<AUnitDinosaurDebugDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oThirstListener;
    /* 0xEC */ Toshi::TListener<AUnitDinosaurDebugDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oWasteListener;
    /* 0x100 */ Toshi::TListener<AUnitDinosaurDebugDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oFatigueListener;
    /* 0x114 */ Toshi::TListener<AUnitDinosaurDebugDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oSocialiseListener;
    /* 0x128 */ Toshi::TListener<AUnitDinosaurDebugDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oStressListener;
    /* 0x13C */ Toshi::TListener<AUnitDinosaurDebugDialog, PGUIPushButton, Toshi::TGUIActionEvent> m_oDeleteListener;
protected:
    virtual void UpdateFields();

public:
    static bool __stdcall OnEnergyValueChange(AUnitDinosaurDebugDialog *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    static bool __stdcall OnHungerValueChange(AUnitDinosaurDebugDialog *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    static bool __stdcall OnThirstValueChange(AUnitDinosaurDebugDialog *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    static bool __stdcall OnWasteValueChange(AUnitDinosaurDebugDialog *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    static bool __stdcall OnFatigueValueChange(AUnitDinosaurDebugDialog *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    static bool __stdcall OnSocialiseValueChange(AUnitDinosaurDebugDialog *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    static bool __stdcall OnStressValueChange(AUnitDinosaurDebugDialog *, PGUISliderBar *, Toshi::TGUIValueChangeEvent *);
    static bool __stdcall OnDeleteAction(AUnitDinosaurDebugDialog *, PGUIPushButton *, Toshi::TGUIActionEvent *);
};

class AUnitDinosaurDialog : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitDinosaurDialog)

public:
    AUnitDinosaurDialog();

private:
    /* 0x6C */ Toshi::TGUIWidget* m_apVaccinated[6];          // names: caller (UpdateFields); one for every disease
    /* 0x84 */ Toshi::TGUIWidget* m_apVaccinatedTexts[6];     // name: guess
    /* 0x9C */ Toshi::TGUIWidget* m_pDiseaseIcon;             // the disease of a sick dinosaur, the cause of death of a dead one
    /* 0xA0 */ Toshi::TGUIWidget* m_pDiseaseName;             // names: caller (the constructor finds "CurrDiseaseName", "SpeciesPanel")
    /* 0xA4 */ Toshi::TGUIWidget* m_pSpeciesPanel;
    /* 0xA8 */ Toshi::TGUIWidget* m_pAlive;                   // names: caller (UpdateFields shows one of the two)
    /* 0xAC */ Toshi::TGUIWidget* m_pDead;
    /* 0xB0 */ Toshi::TGUITextureSection* m_apKillCauseIcons[9];

public:
    virtual ~AUnitDinosaurDialog();
protected:
    virtual void UpdateFields();
};

class AUnitOrdersPopup : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitOrdersPopup)

public:
    virtual ~AUnitOrdersPopup();

public:
    AUnitOrdersPopup();

private:
    /* 0x6C */ int m_iNumOrders;                                  // names: caller (AttachUnit)
    /* 0x70 */ AUnitOrder* m_apOrders[8];
    /* 0x90 */ PGUIButton* m_apButtons[8];
    /* 0xB0 */ Toshi::TListener<AUnitOrdersPopup, PGUIButton, Toshi::TGUIActionEvent> m_aoActionListeners[8];     // name: caller (OnActionEvent)

public:
    static bool __stdcall OnActionEvent(AUnitOrdersPopup*, PGUIButton*, Toshi::TGUIActionEvent*);

public:
    bool OnActionEvent(PGUIButton*, Toshi::TGUIActionEvent*);
    virtual void AttachUnit(Toshi::TManagedPtr<AUnitProxy>);
};

class AUnitRangerDepotVaccineDialog : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitRangerDepotVaccineDialog)

public:
    AUnitRangerDepotVaccineDialog();

private:
    /* 0x6C */ Toshi::TGUIWidget* m_apVaccineButtons[6];         // names: guess (UpdateFields)
    /* 0x84 */ Toshi::TGUIWidget* m_apVaccineLabels[6];
    /* 0x9C */ unsigned char m_unk9C[0x10];

public:
    virtual ~AUnitRangerDepotVaccineDialog();
protected:
    virtual void UpdateFields();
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
    virtual ~AWeatherForecastPopup();

    /* 0x64 */ int m_eShownWeather;     // name: caller (OnUpdate)
    // The widgets of one of the three forecasts
    struct Forecast
    {
        Forecast();
        ~Forecast();

        // Not exported: the function at 0x586890
        void f586890(Toshi::TGUIWidget* dialog, int index);

        // Not exported: the function at 0x5869E0
        void f5869e0(int weather, float temperature, int month);

        /* 0x00 */ Toshi::TGUIWidget* m_apWidgets[3];          // name: guess
    };

    /* 0x68 */ Forecast m_aForecasts[3];                       // name: caller (UpdateAllLabels)

protected:
    virtual void UpdateFields();
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float);

protected:
    void UpdateAllLabels();
};

class AWindowsControlsOptionsDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AWindowsControlsOptionsDialog)

public:
    virtual ~AWindowsControlsOptionsDialog();

public:
    AWindowsControlsOptionsDialog();

protected:
    static bool __stdcall OnAcceptButtonAction(AWindowsControlsOptionsDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event);
    static bool __stdcall OnCancelButtonAction(AWindowsControlsOptionsDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event);

private:
    // One row of the table: an action and the two controls assigned to it. The members are not exported.
    class RowData : public PGUIRowData
    {
    public:
        void f57df60(int column, int control);
        void f57e180(int column, bool selected);    // name of the parameters: caller (OnRowSelect)

        /* 0x1C */ int m_unk1C;
        /* 0x20 */ int m_aiControls[2];             // name: caller (FindControl)
    };

    /* 0x64 */ PGUITableBox* m_pTable;              // name: caller (OnRowSelect)
    /* 0x68 */ PGUIToggleButton* m_pInvertButton;      // names: guess (input map flags 2 and 1, and its first property)
    /* 0x6C */ PGUIToggleButton* m_pUnk6C;
    /* 0x70 */ PGUISliderBar* m_pSensitivitySlider;
    /* 0x74 */ Toshi::TListener<AWindowsControlsOptionsDialog, PGUIButton, Toshi::TGUIActionEvent> m_oAcceptListener;     // name: caller (OnAcceptButtonAction)
    /* 0x88 */ Toshi::TListener<AWindowsControlsOptionsDialog, PGUIButton, Toshi::TGUIActionEvent> m_oCancelListener;     // name: caller (OnCancelButtonAction)
    /* 0x9C */ Toshi::TListener<AWindowsControlsOptionsDialog, PGUIButton, Toshi::TGUIActionEvent> m_oListener9C;
    /* 0xB0 */ bool m_bSelecting;                   // a control is being assigned. name: guess (OnRowSelect sets it)
    /* 0xB4 */ int m_iSelectedColumn;

protected:
    RowData* FindControl(int control);
    void RemoveControl(int control);
    static bool __stdcall OnRowSelect(AWindowsControlsOptionsDialog* dialog, PGUITableBox* table, Toshi::PGUIRowSelectEvent* event);

public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();
};

class AWindowsOptionsDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AWindowsOptionsDialog)

public:
    AWindowsOptionsDialog();

    virtual ~AWindowsOptionsDialog();

private:
    /* 0x64 */ Toshi::TListener<AWindowsOptionsDialog, PGUIButton, Toshi::TGUIActionEvent> m_oSoundListener;
    /* 0x78 */ Toshi::TListener<AWindowsOptionsDialog, PGUIButton, Toshi::TGUIActionEvent> m_oVideoListener;
    /* 0x8C */ Toshi::TListener<AWindowsOptionsDialog, PGUIButton, Toshi::TGUIActionEvent> m_oControlsListener;
    /* 0xA0 */ Toshi::TListener<AWindowsOptionsDialog, PGUIButton, Toshi::TGUIActionEvent> m_oCreditsListener;
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

public:
    void SetGUIDialog(char const *);

protected:
    static bool __stdcall OnSoundButtonAction(AWindowsOptionsDialog *, PGUIButton *, Toshi::TGUIActionEvent *);
    static bool __stdcall OnVideoButtonAction(AWindowsOptionsDialog *, PGUIButton *, Toshi::TGUIActionEvent *);
    static bool __stdcall OnControlsButtonAction(AWindowsOptionsDialog *, PGUIButton *, Toshi::TGUIActionEvent *);
    static bool __stdcall OnCreditsButtonAction(AWindowsOptionsDialog *, PGUIButton *, Toshi::TGUIActionEvent *);
};

class AWindowsScreenResDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AWindowsScreenResDialog)

public:
    virtual ~AWindowsScreenResDialog();

public:
    AWindowsScreenResDialog();

protected:
    static bool __stdcall OnCancelButtonAction(AWindowsScreenResDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event);

private:
    // One mode of the list. name: guess
    class ModeListData : public PGUIItemData
    {
    public:
        ModeListData(const Toshi::TLString& label, int mode)
            : PGUIItemData(1, 5), m_oLabel(label), m_iMode(mode)
        {
        }

        /* 0x18 */ Toshi::TLString m_oLabel;
        /* 0x1C */ int m_iMode;                // name: caller (OnAcceptButtonAction)
    };

    /* 0x64 */ PGUIListBox* m_pModeList;       // name: caller (OnAcceptButtonAction)
    /* 0x68 */ Toshi::TListener<AWindowsScreenResDialog, PGUIButton, Toshi::TGUIActionEvent> m_oAcceptListener;
    /* 0x7C */ Toshi::TListener<AWindowsScreenResDialog, PGUIButton, Toshi::TGUIActionEvent> m_oCancelListener;

public:
    virtual bool OnDeactivate();
public:
    virtual bool OnActivate();

public:
    void SetGUIDialog(const char* name);

protected:
    static bool __stdcall OnAcceptButtonAction(AWindowsScreenResDialog*, PGUIButton*, Toshi::TGUIActionEvent*);
};

class AWindowsSoundOptionsDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AWindowsSoundOptionsDialog)

public:
    virtual ~AWindowsSoundOptionsDialog();

public:
    AWindowsSoundOptionsDialog();

private:
    /* 0x64 */ Toshi::TGUIWidget* m_apSliders[4];         // names: guess (OnFocusChange moves the focus from a label to its slider)
    /* 0x74 */ int m_unk74;
    /* 0x78 */ Toshi::TGUIWidget* m_apSliderLabels[4];
    /* 0x88 */ PGUIListBox* m_pHardwareList;      // names: caller (OnHardwareChange)
    /* 0x8C */ PGUIItemData* m_pSoftwareItem;         // name: guess (the other line of the list)
    /* 0x90 */ PGUIItemData* m_pHardwareItem;
    /* 0x94 */ Toshi::TListener<AWindowsSoundOptionsDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oMusicListener;
    /* 0xA8 */ Toshi::TListener<AWindowsSoundOptionsDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oSFXListener;
    /* 0xBC */ Toshi::TListener<AWindowsSoundOptionsDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oVoiceListener;
    /* 0xD0 */ Toshi::TListener<AWindowsSoundOptionsDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oAmbientListener;
    /* 0xE4 */ Toshi::TListener<AWindowsSoundOptionsDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oListenerE4;
    /* 0xF8 */ Toshi::TListener<AWindowsSoundOptionsDialog, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusListener;
    /* 0x10C */ Toshi::TGUIWidget* m_pVoiceWidget;         // name: guess (its focus starts the voice sample)
    /* 0x110 */ int m_unk110;
    /* 0x114 */ int m_iAmbientSample;                               // name: caller (OnAmbientVolumeValueChange)
    /* 0x118 */ int m_iVoiceSample;            // name: caller (OnVoiceVolumeValueChange)
    /* 0x11C */ Toshi::TListener<AWindowsSoundOptionsDialog, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oHardwareListener;
    /* 0x130 */ bool m_bRestartNotified;          // name: caller (OnHardwareChange)

protected:
    virtual void UpdateFields();
    static bool __stdcall OnMusicVolumeValueChange(AWindowsSoundOptionsDialog* dialog, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event);

public:
    virtual bool OnUpdate(float deltaTime);
public:
    virtual bool OnActivate();

public:
    virtual bool OnDeactivate();

protected:
    static bool __stdcall OnSFXVolumeValueChange(AWindowsSoundOptionsDialog* dialog, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event);

protected:
    static bool __stdcall OnVoiceVolumeValueChange(AWindowsSoundOptionsDialog* dialog, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event);

protected:
    static bool __stdcall OnFocusChange(AWindowsSoundOptionsDialog*, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent*);

protected:
    static bool __stdcall OnHardwareChange(AWindowsSoundOptionsDialog*, PGUIListBox*, Toshi::PGUIItemChangeEvent*);

protected:
    static bool __stdcall OnAmbientVolumeValueChange(AWindowsSoundOptionsDialog* dialog, PGUISliderBar* slider, Toshi::TGUIValueChangeEvent* event);
};

class AWindowsVideoOptionsDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AWindowsVideoOptionsDialog)

public:
    AWindowsVideoOptionsDialog();
    virtual ~AWindowsVideoOptionsDialog();

protected:
    // One choice of a list box; only the value is known.
    class ParamData : public PGUIItemData
    {
    public:
#ifdef PGUIITEMDATA_VALUE_CTOR_INLINED
        ParamData(const Toshi::TLString& name, int value) : PGUIItemData(name, 5), m_iValue(value) {}
#endif

        /* 0x18 */ int m_iValue;                    // name: caller (FindIndex)
    };
    void FillListBoxLowMedHi(PGUIListBox* listBox);
    void FillListBoxOnOff(PGUIListBox* listBox);
    ParamData* FindIndex(PGUIListBox* listBox, int value);

private:
    /* 0x64 */ PGUIListBox* m_apOptionLists[8];     // name: function (OnSelection has one option per list)
    /* 0x84 */ PGUIButton* m_pScreenResButton;       // names: caller (OnAction)
    /* 0x88 */ PGUIButton* m_pAcceptButton;
    /* 0x8C */ PGUIButton* m_pCancelButton;
    /* 0x90 */ PGUISliderBar* m_pContrastSlider;       // names: caller (OnSlider sets the option of each)
    /* 0x94 */ PGUISliderBar* m_pBrightnessSlider;
    /* 0x98 */ PGUISliderBar* m_pGammaSlider;
    /* 0x9C */ unsigned char m_unk9C[0xC];
    /* 0xA8 */ Toshi::TListenerList<AWindowsVideoOptionsDialog, PGUIListBox, Toshi::PGUIItemChangeEvent> m_oSelectionListeners;    // names: caller (constructor)
    /* 0xB8 */ Toshi::TListenerList<AWindowsVideoOptionsDialog, PGUIButton, Toshi::TGUIActionEvent> m_oActionListeners;
    /* 0xC8 */ Toshi::TListenerList<AWindowsVideoOptionsDialog, PGUISliderBar, Toshi::TGUIValueChangeEvent> m_oSliderListeners;
    /* 0xD8 */ bool m_unkD8;
    /* 0xD9 */ bool m_bRestartNoticeShown;           // name: caller (OnAction)
    /* 0xDA */ unsigned char m_unkDA[2];
    /* 0xDC */ AOptionLogic::State m_oState;        // the options before the dialog changed them. name: caller (OnActivate)

public:
    virtual bool OnActivate();
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);
    void Update();

protected:
    virtual void UpdateFields();

public:
    virtual bool OnDeactivate();

public:
    virtual bool OnUpdate(float deltaTime);

protected:
    static bool __stdcall OnSlider(AWindowsVideoOptionsDialog*, PGUISliderBar*, Toshi::TGUIValueChangeEvent*);

    bool OnSlider(PGUISliderBar*, Toshi::TGUIValueChangeEvent*);

protected:
    static bool __stdcall OnAction(AWindowsVideoOptionsDialog*, PGUIButton*, Toshi::TGUIActionEvent*);
    bool OnAction(PGUIButton*, Toshi::TGUIActionEvent*);

protected:
    static bool __stdcall OnSelection(AWindowsVideoOptionsDialog*, PGUIListBox*, Toshi::PGUIItemChangeEvent*);

protected:
    bool OnSelection(PGUIListBox*, Toshi::PGUIItemChangeEvent*);
};

#endif
