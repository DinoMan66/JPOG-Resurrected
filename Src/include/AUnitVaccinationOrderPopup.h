// AUnitVaccinationOrderPopup (SimJP.exe): the popup to order a vaccination.
#ifndef AUNITVACCINATIONORDERPOPUP_H
#define AUNITVACCINATIONORDERPOPUP_H
#include "TObject.h"
#include "AUnitDialog.h"
#include "AUnitDinosaur.h"

namespace Toshi
{
class TGUIActionEvent;
}

class PGUIButton;

namespace Toshi
{
class TGUIScreen;
class TGUIFocusChangeEvent;
}

using Toshi::TClass;
using Toshi::TObject;

class AUnitVaccinationOrderPopup : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitVaccinationOrderPopup)

public:
    AUnitVaccinationOrderPopup();
    virtual ~AUnitVaccinationOrderPopup();

public:
    struct _AVaccineInfo
    {
        _AVaccineInfo() : m_eDisease(static_cast<DISEASE_TYPES>(0)) {}

        /* 0x00 */ DISEASE_TYPES m_eDisease;
    };


protected:
    bool OnScreenFocusChange(Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event);
    _AVaccineInfo& GetVaccineInfoAt(int index);
    static const _AVaccineInfo scoDefaultVaccineInfo;

private:
    static const Toshi::TCString scoNotSickTextureName;
    static const Toshi::TCString scoSickTextureName;

protected:

private:
    bool EnableSpeciesButton() const;
    bool EnableUnitButton() const;
    void HandleVaccinateUnitCommand();
    void HandleVaccinateSpeciesCommand();
    void GetSpeciesNum(int& numUnvaccinated, int& numUnits, DISEASE_TYPES disease);

private:
    /* 0x6C */ Toshi::TListener<AUnitVaccinationOrderPopup, PGUIButton, Toshi::TGUIActionEvent> m_aUnk6C[6];
    /* 0xE4 */ Toshi::TListener<AUnitVaccinationOrderPopup, Toshi::TGUIScreen, Toshi::TGUIFocusChangeEvent> m_oFocusListener;     // name: caller (OnScreenFocusChangeHandler)
    /* 0xF8 */ int m_iNumVaccines;           // name: caller (GetArrayPosOf)
    /* 0xFC */ int m_iIconParameter;         // name: caller (SetHasDisease)
    /* 0x100 */ int m_iSelectedRow;          // name: caller (EnableUnitButton, OnActivate)
    /* 0x104 */ DISEASE_TYPES m_eSelectedDisease;           // name: caller (AddVaccinateTarget)
    /* 0x108 */ float m_fVaccineCost;                       // name: caller (SelectRow)
    /* 0x10C */ int m_iNumUnits;                            // names: caller (SelectRow, GetSpeciesNum)
    /* 0x110 */ int m_iNumUnvaccinated;
    /* 0x114 */ _AVaccineInfo m_aVaccineInfos[7];

protected:
    static bool __stdcall OnScreenFocusChangeHandler(AUnitVaccinationOrderPopup*, Toshi::TGUIScreen*, Toshi::TGUIFocusChangeEvent*);

protected:
    static bool __stdcall OnVaccinateButtonEvent(AUnitVaccinationOrderPopup*, PGUIButton*, Toshi::TGUIActionEvent*);

private:
protected:
    bool OnVaccinateButtonEvent(PGUIButton*, Toshi::TGUIActionEvent*);
private:

protected:
    static bool __stdcall OnActionEvent(AUnitVaccinationOrderPopup*, PGUIButton*, Toshi::TGUIActionEvent*);

private:
protected:
    bool OnActionEvent(PGUIButton*, Toshi::TGUIActionEvent*);
private:

private:
    /* 0x130 */ Toshi::TGUIWidget* m_apVaccineButtons[7];     // name: caller (IsVaccineSelected)
    /* 0x14C */ Toshi::TGUIWidget* m_apRemainingLabels[7];    // names: string (the constructor looks the widgets up by name)
    /* 0x168 */ Toshi::TGUIWidget* m_apCostLabels[7];
    /* 0x184 */ Toshi::TGUIWidget* m_pUnitCostEquation;
    /* 0x188 */ Toshi::TGUIWidget* m_pUnitTotalCost;
    /* 0x18C */ Toshi::TGUIWidget* m_pSpeciesCostEquation;
    /* 0x190 */ Toshi::TGUIWidget* m_pSpeciesTotalCost;
    /* 0x194 */ PGUIButton* m_pVaccinateUnitButton;           // names: caller (OnActionEvent)
    /* 0x198 */ PGUIButton* m_pVaccinateSpeciesButton;
    /* 0x19C */ PGUIButton* m_pCloseButton;
    /* 0x1A0 */ Toshi::TListener<AUnitVaccinationOrderPopup, PGUIButton, Toshi::TGUIActionEvent> m_aButtonListeners[7];
    /* 0x22C */ Toshi::TListener<AUnitVaccinationOrderPopup, PGUIButton, Toshi::TGUIActionEvent> m_oUnitListener;
    /* 0x240 */ Toshi::TListener<AUnitVaccinationOrderPopup, PGUIButton, Toshi::TGUIActionEvent> m_oSpeciesListener;
    /* 0x254 */ Toshi::TListener<AUnitVaccinationOrderPopup, PGUIButton, Toshi::TGUIActionEvent> m_oCloseListener;
    /* 0x268 */ Toshi::TGUITextureSection* m_pNoDiseaseIcon;  // names: caller (SetHasDisease)
    /* 0x26C */ Toshi::TGUITextureSection* m_pDiseaseIcon;

protected:
    void UpdateContextButtons();
    void UpdateVaccineList();

private:
    void RemoveDisease(DISEASE_TYPES);
    void SelectRow(int);
    void AddDisease(DISEASE_TYPES);

protected:
    void SetVaccineAvailable(DISEASE_TYPES, bool);
    int GetArrayPosOf(DISEASE_TYPES) const;

private:
    bool IsVaccineSelected(int);

private:
    void SetHasDisease(int, bool, bool);
    void SetVaccineButtonName(int, DISEASE_TYPES, bool);
    void SetVaccineRemainingLabel(int, float, bool);
    void SetVaccineCost(int, float, bool);
    void AddVaccinateTarget(AUnit *, bool);

public:
    virtual bool OnActivate();
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget);
    virtual bool OnUpdate(float);

private:
    void DisableRow(int);

protected:
    void UpdateAvailableVaccines();

private:
    void VaccinateUnit(AUnit* unit);

private:
    void DisplayOutOfMoneyDialog();

private:
    void VaccinateSpecies(AUnitFactoryUnitType* species);
};

#endif
