// AUnitDinosaur (SimJP.exe): a dinosaur in the park.
#ifndef AUNITDINOSAUR_H
#define AUNITDINOSAUR_H
#include "AWeatherManager.h"
#include "AActiveUnit.h"
#include "ASteer.h"
#include "ADinoInfo.h"
#include "PPropertyValue.h"
#include "AMessagePopupState.h"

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
    enum EMUSTERPRIORITY { };

    float GetDinosaurSize() const;

    enum EDINOAGECATEGORY { };

private:
    TOSHI_DECLARE_CLASS(AUnitDinosaur)

public:
    virtual ~AUnitDinosaur();

    friend class AActiveUnit;

public:
    AUnitDinosaur();
protected:
    __declspec(dllexport) static AAccessorTable* __stdcall StaticGetAccessorTable()
    {
        return &ms_oAccessorTable;
    }
public:
    static void __stdcall ToggleDinoDebugDialogs();
    void SetSurroungTreeMag(float magnitude);

    __declspec(dllexport) unsigned int GetKillCause() const
    {
        return m_uiKillCause;
    }
    __declspec(dllexport) const AGeneticMod& GetDNAMod() const
    {
        return m_oDNAMod;
    }
    __declspec(dllexport) int GetDinoIndex()
    {
        return m_iDinoIndex;
    }
    bool IsOrderAllowed_Serum();
    virtual int GetNumTraits() const;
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
    virtual bool SetKillCause(const Toshi::TCString& cause);
    virtual bool WantKilledEvent() const;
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
    bool IsOrderAllowed_LethalGene();
    bool IsOrderAllowed_Monitor();
    bool IsOrderAllowed_Subdue();
    bool IsOrderAllowed_Retire();
    bool IsOrderAllowed_Analyse();
    bool IsOrderAllowed_Heal();
    bool IsOrderAllowed_Vaccinate();
    bool ExecuteOrder_Subdue();
    bool IsCarnivore() const;
    virtual AGameDialog* GetDialog() const;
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
    static bool __stdcall MatchIsLiveHerbivoreDinosaur(AUnit* unit);
    static bool __stdcall MatchIsLiveCarnivoreDinosaur(AUnit* unit);
    static bool __stdcall MatchIsLiveSickHerbivoreDinosaur(AUnit* unit);
    static bool __stdcall MatchIsLiveSickCarnivoreDinosaur(AUnit* unit);
    static bool __stdcall MatchIsLiveSickDinosaur(AUnit* unit);
    static bool __stdcall MatchIsLiveEnragedDinosaur(AUnit* unit);
    bool IsComatose() const;
    static bool __stdcall MatchIsDinosaur(AUnit* unit);
    static AUnitOrders* __stdcall StaticGetOrders();
    virtual AUnitOrders* GetOrders();

protected:
    static void __stdcall InsertOrders();
    static AUnitOrders* ms_poUnitOrders;    // own copy of the unit orders, built on first use
    virtual AAccessorTable* GetAccessorTable();
    virtual void SetAnimBreakpoints();
    virtual void SetRadius(float radius);
    virtual void SetMass(float mass);
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual Toshi::TLString Imp_GetScreenName() const;

private:

    /* 0x210 */ float m_fMaxSize;                // name: string "MaxSize"
    /* 0x214 */ signed char m_cDNA;
    /* 0x215 */ unsigned char m_unk215[3];
    /* 0x218 */ int m_iDinoIndex;
    /* 0x21C */ unsigned int m_uiUnitCountIdentifier;
    void SetDNAModData(bool);
    /* 0x220 */ int m_unk220;
    /* 0x224 */ float m_unk224;
    /* 0x228 */ float m_unk228;
    /* 0x22C */ unsigned char m_ucDinoFlags;
    /* 0x22D */ unsigned char m_unk22D[3];
    /* 0x230 */ unsigned int m_uiDisease;
    /* 0x234 */ float m_fSeverity;               // name: string "Severity"
    /* 0x238 */ float m_afVaccinationEndTime[7];
    /* 0x254 */ float m_fKillExpScore;
    /* 0x258 */ int m_iKillCount;
    /* 0x25C */ unsigned int m_uiKillCause;
    /* 0x260 */ EMUSTERPRIORITY m_eMusterPriority;
    /* 0x264 */ float m_fHealthFlashTime;
    /* 0x268 */ float m_fUnk268;
    /* 0x26C */ unsigned int m_uiCurrentSerum;
    /* 0x270 */ float m_fSerumEndTime;           // name: string "SerumEndTime"
    /* 0x274 */ float m_fRampageTime;
    /* 0x278 */ float m_fRampageRate;      // name: invented - 1 / the maximum rampage time
    /* 0x27C */ AGeneticMod m_oDNAMod;
    /* 0x284 */ ASteerTraits m_oSteerTraits;
    /* 0x2B0 */ unsigned char m_unk2B0;
    /* 0x2B1 */ unsigned char m_unk2B1[3];
    /* 0x2B4 */ Toshi::TListener<AUnitDinosaur, AMessagePopupState, AMessagePopupState::ResponseEvent> m_unk2B4;
    /* 0x2C8 */ Toshi::TListener<AUnitDinosaur, AMessagePopupState, AMessagePopupState::ResponseEvent> m_unk2C8;
    /* 0x2DC */ Toshi::TListener<AUnitDinosaur, AMessagePopupState, AMessagePopupState::ResponseEvent> m_unk2DC;
    /* 0x2F0 */ Toshi::TListener<AUnitDinosaur, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oBadWeatherRetireListener;    // name: caller (ExecuteOrder_Retire)

    static AAccessorTable ms_oAccessorTable;
    static bool ms_bDinoDebugDialogs;
    static const char* m_szKillCause[];
    static const unsigned int* const m_auKillCauseIDs;

public:
    virtual void GetStatsEx(AUnit::Statistic* statistics, float* values, unsigned int* flags, int count) const;

protected:
    virtual Toshi::TClass& GetSteerClass() const;

public:
    bool DecreaseRampageTime(float time);

public:
    void GetSpeciesEra(PPropertyValue&);
    void GetLifespan(PPropertyValue&);
    void GetHealth(PPropertyValue&);
    void GetActivity(PPropertyValue&);
    void GetDiseaseName(PPropertyValue&);
public:
    virtual void GetStats(AUnit::Statistic *, float *, unsigned int *, int) const;

public:
    virtual void SetSize(float);

public:
    virtual void SetSizeDeltaIncr(float, float);

public:
    virtual void SetSizeDeltaDecr(float, float);

public:
    virtual int GetTraitIndex(Toshi::TCString const &);

public:
    virtual void HurtUnit(float, AUnit::UnitHurtType, AUnit *);

public:
    virtual void HealUnit(float, AUnit::UnitHealType, AUnit *);

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual bool MakeSick(unsigned int, float);

public:
    virtual bool UpdateSickness(float);

public:
    virtual bool OnCreate();

public:
    virtual void OnDestroy();

protected:
    virtual void Imp_UpdateControl(float);

public:
    virtual void BloodCallback(AAnimBreakpoint const *);

public:
    virtual Toshi::TSphere const & GetBoundingSphere() const;

public:
    virtual bool IsEnraged() const;

public:
    virtual AParam AddKillExperience(AParams const &);

public:
    virtual AParam SetMusterSteering(AParams const &);

    // virtual functions in the original vtable order
public:
    virtual void SubdueDino(float);
    virtual void HealDino(float);
    virtual void Vaccinate(unsigned int);
    virtual int GetKillCount() const;
    virtual bool GetStuckFlag() const;
protected:
    virtual void UpdateUnitVariables(float);
    virtual void UpdateAge(float);
    virtual void SetAgeCategory();
    virtual void UpdateDinoSize();
    virtual void OnAgeChange(EDINOAGECATEGORY previous, EDINOAGECATEGORY age);

public:
    void MusterUnit(const Toshi::TVector3& position, const AUnit& unit, EMUSTERPRIORITY priority);
    void ClearComatose();

public:
    float GetSpeciesCrowding() const;

private:
    void ShowVaccinationDialog();
    void ShowRetireDialog();

private:
    static bool __stdcall OnBadWeatherMsgBoxHandler_Retire(AUnitDinosaur *, AMessagePopupState *, AMessagePopupState::ResponseEvent *);
    static bool __stdcall OnBadWeatherMsgBoxHandler_Vaccinate(AUnitDinosaur *, AMessagePopupState *, AMessagePopupState::ResponseEvent *);

public:
    bool ExecuteOrder_Retire();
    bool ExecuteOrder_Move();
    bool ExecuteOrder_Vaccinate();
    void GetUserNameA(PPropertyValue& value);
    bool ExecuteOrder_Heal();
    bool ExecuteOrder_SpeciesInfo();

private:
    static bool __stdcall OnVaccinationMsgBoxHandler(AUnitDinosaur* unit, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event);

protected:
    static bool __stdcall OnRetireConfirmMsgBoxHandler(AUnitDinosaur *, AMessagePopupState *, AMessagePopupState::ResponseEvent *);

public:
    static int __stdcall GetNumSickDinosaurs();
    static bool __stdcall MatchIsLiveEnragedHerbivoreDinosaur(AUnit *);
    static bool __stdcall MatchIsLiveEnragedCarnivoreDinosaur(AUnit *);

public:
    float GetAgeInYears() const;

public:
    bool IsVaccinated(DISEASE_TYPES) const;

public:
    void EnableShadow(bool enable);

private:
    enum EDINOWEATHERBIAS                           // names: function (IsWetWeatherBiased, IsDryWeatherBiased)
    {
        WEATHERBIAS_DRY,
        WEATHERBIAS_WET,
        WEATHERBIAS_NONE
    };

    static float sm_fDriveModifers[2][3][13];       // two diets, three biases, the drives
    static EDINOWEATHERBIAS sm_eWeatherBias;

public:
    static void __stdcall SetWeatherBias(AWeatherManager::WEATHERTYPE weather);
};

#endif
