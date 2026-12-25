// AHatcheryComponent (SimJP.exe): the hatchery that produces dinosaurs.
#ifndef AHATCHERYCOMPONENT_H
#define AHATCHERYCOMPONENT_H
#include "AUnitComponent.h"
#include "ADinoInfo.h"
#include "AUnit.h"
#include "TArray.h"
#include "TManagedPtr.h"

class AAccessorTable;
class PPropertyValue;

struct ADinoDatabase
{
    /* 0x000 */ unsigned char m_unk00[0x2C];
    /* 0x02C */ ADinoInfo m_aDinoInfo[40];
    /* 0xA2C */ int m_iNumDinoTypes;
};

extern ADinoDatabase* g_850064;
extern AAccessorTable g_8b6b90;

class AHatcheryComponent : public AUnitComponent
{
    friend class AMission;

    TOSHI_DECLARE_CLASS(AHatcheryComponent)

public:
    AHatcheryComponent();
    virtual ~AHatcheryComponent();

public:
    int GetMaxDinoTypes() const;
    bool IsValidCurrentDinoType() const;
    const ADinoInfo* GetCurrentDinoInfo() const;
private:
    bool TimsIsValidDinoType(int type) const;
    void DinoCostHit();
    void RefundDinoCost(int cost);
    void CancelDinoProductionRebate();
    float GetProgress();
    void ResetDinoSettings();
    void ResetDinoTime(bool reset);
    void ChangeNumberDemanded(int amount, bool notify, bool charge);
public:
    void SetPopControlledType(int type, int value);
    void SetIncubationMult(float mult);
    void SetLethalGene(const PPropertyValue& value);
    void CanModifyActivateToggle(bool& visible, bool& enabled);
    virtual bool IsPathExitUnlocked(const AUnit& unit, int path);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsDinoProductionEnabled() const
    {
        return m_bProductionEnabled;
    }
    virtual AAccessorTable* GetAccessorTable();
    bool GetGrowthAcceleratorActive();
    int GetNumberDemanded() const;
    int GetCurrentDinoType() const;

private:
    /* 0x10 */ bool m_bVaccinationUpgrade;
    /* 0x11 */ unsigned char m_unk11[3];
    /* 0x14 */ int m_eCurrentDinoClass;
    /* 0x18 */ int m_iCurrentDinoType;
    /* 0x1C */ int m_iNumberDemanded;
    /* 0x20 */ int m_eNotifyMode;
    /* 0x24 */ float m_fNextReleaseTime;         // name: string "NextReleaseTime"
    /* 0x28 */ int m_iCarnAuxPlayItem;           // name: string "CarnAuxPlayItem"
    /* 0x2C */ int m_iHerbAuxPlayItem;           // name: string "HerbAuxPlayItem"
    /* 0x30 */ float m_fLastAuxPlayTime;         // name: string "LastAuxPlayTime"
    /* 0x34 */ float m_fAuxPlayTimePeriod;       // name: string "AuxPlayTimePeriod"
    /* 0x38 */ int m_iTopGrateAnimation;         // name: string "TopGrateAnim"
    /* 0x3C */ int m_iMainDoorAnimation;         // name: string "MainDoorAnim"
    /* 0x40 */ int m_iDinoCostPaid;              // name: string "DinoCostPaid"
    /* 0x44 */ int m_iDinoCostTotal;             // name: string "DinoCostTotal"
    /* 0x48 */ float m_fCostHitTime;             // name: string "CostHitTime"
    /* 0x4C */ int m_iBatchLeft;                 // name: string "BatchLeft"
    /* 0x50 */ float m_fBatchTime;               // name: string "BatchTime"
    /* 0x54 */ float m_fGrowTime;                // name: string "GrowTime"
    /* 0x58 */ bool m_bGrowthAccelerator;
    /* 0x59 */ bool m_bProductionEnabled;
    /* 0x5A */ bool m_bDinoPopControlEnabled;
    /* 0x5B */ bool m_bDinoTypeRefreshed;        // name: caller (RefreshDinoType)
    /* 0x5C */ float m_fIncubationMult;
    /* 0x60 */ int m_iNumDinoTypes;              // name: string "NumDinoTypes"
    /* 0x64 */ Toshi::TArray<int> m_aiPopControlledTypes;

public:
    void GetNotifyMode(PPropertyValue& value);
    void ModifyNotifyMode(const PPropertyValue& value);
    void GetProgress(PPropertyValue& value);
    void SetVaccinationUpgrade(const PPropertyValue& value);
    void GetActivateToggle(PPropertyValue& value);
    void SetActivateToggle(const PPropertyValue& value);
    void ModifyCurrentDinoClass(const PPropertyValue& value);
    void GetCurrentDinoType(PPropertyValue& value);
    void GetCurrentDinoNumber(PPropertyValue& value);
    void GetCurrentDinoClass(PPropertyValue& value);

private:
    void ResetDinoPopLists();

public:
    void SetDinoPopControlEnabled(bool);

public:
    void SetDinoProductionEnabled(bool);

public:
    void CanModifyNotifyMode(bool& canEnable, bool& canDisable);

private:
    /* 0x74 */ Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >* m_aDinoPopLists;  // name: caller (ResetDinoPopLists)

public:
    void CanModifyCurrentDinoClass(bool&, bool&);
    void CanModifyCurrentDinoType(bool&, bool&);
    void ModifyCurrentDinoType(const PPropertyValue&);
    void SetCurrentDinoNumber(const PPropertyValue&);
    void CanModifyCurrentDinoNumber(bool&, bool&);
    void ModifyCurrentDinoNumber(const PPropertyValue&);
    void SetGrowthAccelerator(const PPropertyValue&);
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual int GetPathCodeForName(Toshi::TPCString const &);

public:
    virtual bool IsPathEntryUnlocked(AUnit const &, int);

public:
    virtual void UnitEnteredPath(AUnit &, int);

public:
    virtual void UnitExitedPath(AUnit &, int);

protected:
    virtual void Imp_UpdateControl(float);

private:
    int GetNextDinoType(int) const;

public:
    void RefreshDinoType();

private:
    void ReleaseDinosaurBatch();
    void ReleaseDinosaur();
    int GetPreviousDinoType(int) const;
    bool IsValidDinoType(int) const;
    void PlayFeedingAnimation();
    void ForceOpenDoors(bool, ADinoInfo const *);
    void InitNextPopControlDino();
    int NumPopControlDinosRequired(int);
    void UpdateDinoPopList();
};

#endif
