// AMission (SimJP.exe): one mission and the script functions it offers.
#ifndef AMISSION_H
#define AMISSION_H
#include "AMiniGameState.h"
#include "TObject.h"
#include "AActiveUnit.h"
#include "AParkInfo.h"
#include "AParkManager.h"
#include "APhotoAlbum.h"
#include "ACommonBuildingComponent.h"
#include "AMissionController.h"

class AMiniGameState;

using Toshi::TClass;
using Toshi::TObject;

struct AMissionDefinition
{
    /* 0x00 */ unsigned char m_unk00[0x40];
    /* 0x40 */ int m_iNumObjectives;
};

struct ADinoList
{
    /* 0x000 */ unsigned char m_unk00[0xA30];
    /* 0xA30 */ int m_iNumDinoTypes;
};

class ASaveData;
class ACorporateInfo : public Toshi::TObject
{
public:
    enum INGENCEO { };
    INGENCEO GetCurrentCEO() const;
    /* 0x04 */ float m_fCphilFinal;
    /* 0x08 */ float m_fCphil;
public:
    void ForceSetCphil(float value);
    void Create();

    TOSHI_DECLARE_CLASS(ACorporateInfo)

public:
    float GetCurrentTaxRate();

public:
    ACorporateInfo();

private:
    /* 0x0C */ float m_fNextUpdateTime;

public:
    float GetCurrentCPHIL();

public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
};

class AMiniGameController : public Toshi::TObject
{
public:
    void ClearAllParams();
    static void __stdcall ToggleCheatVehicleShootMode();
public:
    struct MiniGameControllerEvent { };
    Toshi::TEmitter<AMiniGameController, MiniGameControllerEvent>& GetEventEmitter();
    __declspec(dllexport) void SetDefaultParamList(const int& list)
    {
        m_iDefaultParamList = list;
    }
    void SetParam(const int& list, const AParams& params, const AParams& result);
    void AddParam(const int& list, const AParams& params, const AParams& result);

private:
    /* 0x04 */ unsigned char m_unk04[0x10];
    /* 0x14 */ int m_iDefaultParamList;
    /* 0x18 */ unsigned char m_unk18[0x14];
    /* 0x2C */ Toshi::TEmitter<AMiniGameController, MiniGameControllerEvent> m_oEventEmitter;

    TOSHI_DECLARE_CLASS(AMiniGameController)

public:
    AMiniGameController();

private:
    static bool __stdcall OnMiniGameEvent(AMiniGameController*, AMiniGameState*, AMiniGameState::MiniGameEvent*);
};

extern ADinoList* g_850064;
extern APlayerInfo* g_85004c;
extern AParkInfo* g_850048;
extern AParkManager* g_850030;
extern APhotoAlbum* g_850044;
extern ACorporateInfo* g_850050;
extern AMiniGameController* g_85003c;
extern bool g_850460;
extern bool g_84e550;
extern class AWeatherManager* g_8500a0;
extern class AMissionController* g_852e44;

class ABuildingArrow
{
public:
    void f6aafb0(const bool& visible);
};

class AMission : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMission)

public:
    virtual bool IsSerialiseable();
    bool HasResumed();
    AParams& GetVars();
    AParam GetDinoCount(const AParams& params, AParams& result);
    AParam LockCurrentWeather(const AParams& params, AParams& result);
    AParam RemoveBuildingArrow(const AParams& params, AParams& result);
    AParam HasMissionTimerElapsed(const AParams& params, AParams& result);
    AParam StartMissionTimer(const AParams& params, AParams& result);
    AParam StartTimer(const AParams& params, AParams& result);
    AParam HasTimerElapsed(const AParams& params, AParams& result);
    AParam SetHintFlag(const AParams& params, AParams& result);
    AParam SetObjectiveStatus(const AParams& params, AParams& result);
    AParam TriggerConditionMet(const AParams& params, AParams& result);
    AParam SetAreaTriggerColour(const AParams& params, AParams& result);
    AParam GetVisitorSatisfaction(const AParams& params, AParams& result);
    AParam SetDinoLysineLevel(const AParams& params, AParams& result);
    AParam CheckDinoLysineLevels(const AParams& params, AParams& result);
    AParam SetDiseaseLevel(const AParams& params, AParams& result);
    AParam DinoHunted(const AParams& params, AParams& result);
    AParam MakeDinoEscape(const AParams& params, AParams& result);
    AParam GetCurrentFunds(const AParams& params, AParams& result);
    AParam GetParkRating(const AParams& params, AParams& result);
    AParam GetCleanerCount(const AParams& params, AParams& result);
    AParam GetPhotosAvailable(const AParams& params, AParams& result);
    AParam GetPhotosUsed(const AParams& params, AParams& result);
    AParam GetTotalPhotoScore(const AParams& params, AParams& result);
    AParam ResetPhotoAlbum(const AParams& params, AParams& result);
    AParam SetMissionWon(const AParams& params, AParams& result);
    AParam RemoveGenericDestRadarTarget(const AParams& params, AParams& result);
    AParam ClearAllMiniGameParams(const AParams& params, AParams& result);
    AParam SendVisitors(const AParams& params, AParams& result);
    AParam FencesUpgraded(const AParams& params, AParams& result);
    AParam TreesPlanted(const AParams& params, AParams& result);
    AParam GetIngenCEO(const AParams& params, AParams& result);
    AParam GetVisitorCount(const AParams& params, AParams& result);
    AParam GetEscapedDinoCount(const AParams& params, AParams& result);
    AParam IsDisplayingHelpDialog(const AParams& params, AParams& result);
    bool IsVictorious();
    AParam OpenPark(const AParams& params, AParams& result);
    AParam SetParkOpen(const AParams& params, AParams& result);
    AParam SetEmergencyMode(const AParams& params, AParams& result);
    AParam SendWeather(const AParams& params, AParams& result);
    AParam SetCPHIL(const AParams& params, AParams& result);
    AParam SetDefaultMiniGameParamList(const AParams& params, AParams& result);
    AParam SetMaximumPhotos(const AParams& params, AParams& result);
    AParam SetMiniGameParam(const AParams& params, AParams& result);
    AParam AddMiniGameParam(const AParams& params, AParams& result);
    AParam NumCompleteObjectives(const AParams& params, AParams& result);
    AParam GetObjectiveStatus(const AParams& params, AParams& result);
    AParam HasMiniGameEnded(const AParams& params, AParams& result);
    AParam HasSafariJeepReturned(const AParams& params, AParams& result);
    AParam IsMiniGameUnitDestroyed(const AParams& params, AParams& result);
    AParam SetCurrentMiniGameParamList(const AParams& params, AParams& result);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ AMissionDefinition* m_pDefinition;
    /* 0x14 */ int m_iNumCompleted;
    /* 0x18 */ unsigned char m_aVars[0xC];
    /* 0x24 */ unsigned int m_uiFlags;
    /* 0x28 */ bool m_bResumed;
    /* 0x29 */ unsigned char m_unk29[3];
    /* 0x2C */ float m_afTimers[6];
    /* 0x44 */ float m_fMissionTimer;
    /* 0x48 */ unsigned char m_unk48[0x2C];
    /* 0x74 */ int m_iCurrentMiniGameParamList;
    /* 0x78 */ unsigned char m_unk78[4];
    /* 0x7C */ bool m_unk7C;
    /* 0x7D */ unsigned char m_unk7D[3];
    /* 0x80 */ class ABuildingArrow* m_pBuildingArrow; // name: caller (RemoveBuildingArrow)
    /* 0x84 */ unsigned char m_unk84[0x1C];
    /* 0xA0 */ int m_iHintFlags; // name: caller (SetHintFlag)

public:
    AParam GetParkMode(const AParams& params, AParams& result);

private:
    bool HasCompletedPhotoRequirements();
    bool AddPhotoRequirementDinosaurInState(const Toshi::TCString& name, const Toshi::TCString& state, const int& count);
    bool AddPhotoRequirementDinosaur(const Toshi::TCString& name, const int& count);
};

#endif
