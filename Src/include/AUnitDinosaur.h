// AUnitDinosaur (SimJP.exe): a dinosaur in the park.
#ifndef AUNITDINOSAUR_H
#define AUNITDINOSAUR_H
#include "AActiveUnit.h"
#include "ASteer.h"
#include "AParkManager.h"
#include "ADinoInfo.h"
#include "PPropertyValue.h"

class AGameDialog;

namespace Toshi
{
class TLString;
}

enum DISEASE_TYPES { };

class ADinoAllTypes
{
public:
    /* 0x00 */ unsigned char m_unk00[0x2C];
    /* 0x2C */ ADinoInfo m_aDinoInfo[1];
};

extern ADinoAllTypes* g_pDinoAllTypes;
extern float g_8c5468;  // copied by SetHealthFlash

class AUnitDinosaur : public AActiveUnit
{
public:
    float GetDinosaurSize() const;

    enum EDINOAGECATEGORY { };

private:
    TOSHI_DECLARE_CLASS(AUnitDinosaur)

public:
    AUnitDinosaur();
protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();
public:
    static void __stdcall ToggleDinoDebugDialogs();

    unsigned int GetKillCause() const;
    const AGeneticMod& GetDNAMod() const;
    int GetDinoIndex();
    bool IsOrderAllowed_Serum();
    virtual int GetNumTraits() const;
    virtual bool GetStuckFlag() const;
    virtual void SetStuckFlag(bool stuck);
    bool SetHealthFlash();
    float GetRampageTime();
    bool SetMaxRampageTime(float time);
    bool SetRampageTime(float time);
    bool AddKillExpScore(int score, float time, bool notify);
    virtual AParam HasBumbleFoot(const AParams& params);
    virtual AParam HasTickInfestation(const AParams& params);
    const char* GetKillCauseString(unsigned int cause);
    virtual bool SetKillCause(unsigned int cause);
    virtual bool WantKilledEvent() const;
    virtual int GetKillCount() const;
    virtual float GetKillExpScore() const;
    void GetExperience(PPropertyValue& value);
    void GetDNA(PPropertyValue& value);
    void GetAge(PPropertyValue& value);
    void GetSpeciesRating(PPropertyValue& value);
    void GetSpeciesName(PPropertyValue& value);
    unsigned int GetCurrentSerum() const;
    void UseSerum(unsigned int serum);
    bool HasLethalGene() const;
    float GetVaccinationEndTime(DISEASE_TYPES disease) const;
    unsigned int GetDisease() const;
    virtual bool IsSick() const;
    virtual unsigned int GetUnitCountIdentifier();
    virtual void SetUnitCountIdentifier(unsigned int identifier);
    virtual bool DoesHaveUnitCountIdentifier();
    bool IsOrderAllowed_SpeciesInfo();
    bool ExecuteOrder_LethalGene();
    bool ExecuteOrder_Monitor();
    bool ExecuteOrder_Serum();
    bool ExecuteOrder_Analyse();
    bool IsOrderAllowed_Move();
    virtual const ASteerTraits* GetUnitSteerTraits();
    void SetTreeUpdateNeeded(bool needed);
    bool IsTreeUpdateQueued();
    virtual float GetMusterRange();
    void MakeStressed();
    float GetLifespan();
    bool IsProperDinosaur() const;
    const ADinoInfo* GetDinoInfo() const;
    virtual bool ShowDetailsIfInfoState();

    static bool __stdcall MatchIsLiveDinosaur(AUnit* unit);
    static bool __stdcall MatchIsDinosaur(AUnit* unit);

protected:
    virtual AAccessorTable* GetAccessorTable();
    virtual void UpdateDinoSize();
    virtual void OnAgeChange(EDINOAGECATEGORY previous, EDINOAGECATEGORY age);
    virtual void SetAnimBreakpoints();
    virtual void SetRadius(float radius);
    virtual void SetMass(float mass);
    virtual void Imp_UpdateAesthetics(float deltaTime);

private:
    void f4bfad0(float unk);

    /* 0x190 */ unsigned char m_unk190[0x84];
    /* 0x214 */ signed char m_cDNA;
    /* 0x215 */ unsigned char m_unk215[3];
    /* 0x218 */ int m_iDinoIndex;
    /* 0x21C */ unsigned int m_uiUnitCountIdentifier;
    /* 0x220 */ unsigned char m_unk220[0xC];
    /* 0x22C */ unsigned char m_ucDinoFlags;
    /* 0x22D */ unsigned char m_unk22D[3];
    /* 0x230 */ unsigned int m_uiDisease;
    /* 0x234 */ unsigned char m_unk234[4];
    /* 0x238 */ float m_afVaccinationEndTime[7];
    /* 0x254 */ float m_fKillExpScore;
    /* 0x258 */ int m_iKillCount;
    /* 0x25C */ unsigned int m_uiKillCause;
    /* 0x260 */ unsigned char m_unk260[4];
    /* 0x264 */ float m_fHealthFlashTime;
    /* 0x268 */ unsigned char m_unk268[4];
    /* 0x26C */ unsigned int m_uiCurrentSerum;
    /* 0x270 */ unsigned char m_unk270[4];
    /* 0x274 */ float m_fRampageTime;
    /* 0x278 */ unsigned char m_unk278[4];
    /* 0x27C */ AGeneticMod m_oDNAMod;
    /* 0x284 */ ASteerTraits m_oSteerTraits;
    /* 0x2A4 */ unsigned char m_unk2A4[0x60];

    static AAccessorTable ms_oAccessorTable;
    static bool ms_bDinoDebugDialogs;
    static const char* ms_apszKillCauses[];

public:
    virtual void GetStatsEx(AUnit::Statistic* statistics, float* values, unsigned int* flags, int count) const;

protected:
    virtual Toshi::TClass& GetSteerClass() const;

public:
    bool DecreaseRampageTime(float time);
};

#endif
