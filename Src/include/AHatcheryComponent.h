// AHatcheryComponent (SimJP.exe): the hatchery that produces dinosaurs.
#ifndef AHATCHERYCOMPONENT_H
#define AHATCHERYCOMPONENT_H
#include "AUnitComponent.h"
#include "ADinoInfo.h"

class AAccessorTable;
class PPropertyValue;

struct ADinoDatabase
{
    /* 0x000 */ unsigned char m_unk00[0x2C];
    /* 0x02C */ ADinoInfo m_aDinoInfo[40];
    /* 0xA2C */ int m_iNumDinoTypes;
};

extern ADinoDatabase* g_850064;
extern unsigned char g_8b6b90[];

class AHatcheryComponent : public AUnitComponent
{
    TOSHI_DECLARE_CLASS(AHatcheryComponent)

public:
    int GetMaxDinoTypes() const;
    const ADinoInfo* GetCurrentDinoInfo() const;
private:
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
    bool IsDinoProductionEnabled() const;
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
    /* 0x24 */ unsigned char m_unk24[0x34];
    /* 0x58 */ bool m_bGrowthAccelerator;
    /* 0x59 */ bool m_bProductionEnabled;
    /* 0x5A */ bool m_bDinoPopControlEnabled;
    /* 0x5B */ unsigned char m_unk5B[0x1];
    /* 0x5C */ float m_fIncubationMult;
    /* 0x60 */ unsigned char m_unk60[0x10];
    /* 0x70 */ int* m_piPopControlledTypes;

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
};

#endif
