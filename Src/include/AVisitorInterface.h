// AVisitorInterface (SimJP.exe): behaviour and state of a park visitor.
#ifndef AVISITORINTERFACE_H
#define AVISITORINTERFACE_H
#include "AMoveAnimationSet.h"
#include "AVisitorBehaviour.h"
#include "AExperienceModifierSet.h"
#include "TObject.h"
#include "TPString.h"
#include "AActiveUnit.h"
#include "AActionValues.h"

class AMoveAnimationSet;

class AEQualities : public AQualities
{
public:
    __declspec(dllexport) AEQualities() {}
    __declspec(dllexport) virtual ~AEQualities()
    {
    }
    int GetNumDinoSpeciesSeen() const;
    bool HaveSeenDinoType(int type) const;
    void UpdateDinoTypeAsSeen(int type);

    enum ExpQualityComments { };
    ExpQualityComments GetCommentForDinoExp(const class AExperienceModifiers& modifiers) const;

private:
    float CalculateDinosaurExperience(const class AExperienceModifiers& modifiers, ExpQualityComments& comment) const;

public:

public:
    float GetDinosaurExperience(const class AExperienceModifiers& modifiers) const;
};

class ANamedAnimation;
class AExperienceModifiers;
class AVisComponent;

// The text, the icon and the chance of a state or a thought of a visitor
struct __declspec(dllexport) AVisitorStateThoughtData
{
    /* 0x00 */ const char* m_szName;
    /* 0x04 */ int m_unk04;
    /* 0x08 */ int m_unk08;                  // -1: none
    /* 0x0C */ int m_unk0C;                  // -1: none
    /* 0x10 */ float m_unk10;
    /* 0x14 */ int m_unk14;
    /* 0x18 */ int m_iTextID;                // name: guess (the values are numbers of the text file)
    /* 0x1C */ int m_unk1C;

    AVisitorStateThoughtData& operator=(const AVisitorStateThoughtData& other)
    {
        m_szName = other.m_szName;
        m_unk04 = other.m_unk04;
        m_unk08 = other.m_unk08;
        m_unk0C = other.m_unk0C;
        m_unk10 = other.m_unk10;
        m_unk14 = other.m_unk14;
        m_iTextID = other.m_iTextID;
        m_unk1C = other.m_unk1C;
        return *this;
    }
};

class AVisitorData
{
public:
    static const AVisitorStateThoughtData sm_caVisitorStateData[];
    static const AVisitorStateThoughtData sm_caVisitorThoughtData[];

    enum VisitorStates { };
    enum VisitorThoughts { };

public:
    AVisitorData& operator=(AVisitorData const&);
};

class AAttachmentObjectTypeData;

class __declspec(dllexport) AVisitorTypeInfo
{
public:
    AVisitorTypeInfo();
    ~AVisitorTypeInfo();
    const Toshi::TPCString& GetTypeName() const;

public:
    enum FlagConstants { };
    enum VisitorExperienceType { };

public:
    /* 0x00 */ Toshi::TPCString m_oTypeName;
    /* 0x04 */ unsigned char m_ucFlags;
    /* 0x05 */ unsigned char m_unk05[3];
    /* 0x08 */ VisitorExperienceType m_eExperienceType;
public:
    VisitorExperienceType GetExperienceType() const;
    unsigned int GetFlags() const;
    bool IsVip() const;
    bool IsSpecial() const;
    // In-class inline: the original never calls it out of line.
    bool IsMale() const
    {
        return GetFlagConstant((FlagConstants)1);
    }

private:
    // AVisitorInterface tests the flags without a call; the exported IsVip, IsSpecial and IsMale call this function, so the
    // files that hold them see only the declaration (TU-split rule, MATCHING_NOTES).
#ifdef AVISITORTYPEINFO_FLAGS_NOT_INLINED
    bool GetFlagConstant(AVisitorTypeInfo::FlagConstants flag) const;
#else
    bool GetFlagConstant(AVisitorTypeInfo::FlagConstants flag) const
    {
        return (m_ucFlags & flag) != 0;
    }
#endif

public:
    bool Load(Toshi::TPCString const &, VisitorExperienceType, PProperties const *);
};

struct __declspec(dllexport) AVisitorCommentData
{
    /* 0x00 */ int m_iFirstComment;         // the text of the first of them; name: caller (AParkInfo::GetVisitorThoughtFromIndex)
    /* 0x04 */ int m_iNumComments;          // name: caller (AParkInfo::GetVisitorThoughtFromIndex)
};

// A thought or a state of a visitor, as the guest book sees it
struct AVisitorGuestbookEntry
{
    /* 0x00 */ int m_iMaleSound;            // names: caller (ChangeVisitorState plays one of them)
    /* 0x04 */ int m_iFemaleSound;
    /* 0x08 */ float m_fWeight;             // name: caller (GetGuestbookWeightForIndex)
    /* 0x0C */ int m_iPriority;             // name: caller (GetPriorityThought)
    /* 0x10 */ AVisitorCommentData m_oComments;
    /* 0x18 */ int m_unk18[2];
};

// Indices into the texts that make up the name of a visitor
struct __declspec(dllexport) AVisitorNameInfo
{
    enum Style
    {
        STYLE_FULL_NAME = 0,        // names: guess (AVisitorAllTypes::GetVisitorName)
        STYLE_NAME_AND_LOCATION = 1
    };

    /* 0x00 */ unsigned char m_ucFirstNameIndex; // name: string "FirstNameIndex"
    /* 0x01 */ unsigned char m_ucLastNameIndex;  // name: string "LastNameIndex"
    /* 0x02 */ unsigned char m_ucLocationIndex;  // name: string "LocationIndex"
};

using Toshi::TClass;
using Toshi::TObject;

class AVisitorAllTypes : public Toshi::TObject
{
public:
    AVisitorTypeInfo& GetTypeInfo(unsigned char type);
    const AExperienceModifiers* GetExperienceModifiersForType(int type);
public:
    // Inline in the original (exported beside CreateIfNeeded): FindType reads the count without a call.
    __declspec(dllexport) unsigned char GetNumTypes()
    {
        return m_apTypeInfo.m_count;
    }
    int FindType(int experienceType, unsigned int flags);
    AAttachmentObjectTypeData* GetAttachmentTypeData(int index);

private:
    enum
    {
        NUM_ATTACHMENT_TYPES = 7
    };

    /* 0x04 */ Toshi::TArray<AVisitorTypeInfo*> m_apTypeInfo;
    /* 0x14 */ int m_unk14;
    /* 0x18 */ int m_unk18;
    /* 0x1C */ int m_unk1C;
    /* 0x20 */ int m_unk20;
    /* 0x24 */ int m_unk24;
    /* 0x28 */ AAttachmentObjectTypeData* m_apAttachmentTypeData[NUM_ATTACHMENT_TYPES];

    TOSHI_DECLARE_CLASS(AVisitorAllTypes)

public:
    AVisitorAllTypes();
    virtual ~AVisitorAllTypes();

private:
    /* 0x44 */ AMoveAnimationSet m_oMoveAnimations;
    /* 0xE4 */ AExperienceModifiers m_aExperienceModifiers[4];

private:
    void Create();
    void LoadTypeSection(const PProperties* properties, AVisitorTypeInfo::VisitorExperienceType experienceType);
    void LoadAttachments(const PProperties* properties);
    void LoadAttachmentDataSection(int type, int set, int index, const PProperties* properties);

public:
    __declspec(dllexport) void CreateIfNeeded()
    {
        if (m_apTypeInfo.m_count == 0)
            Create();
    }

public:
    unsigned char ChooseRandomVisitorType();
    Toshi::TLString GetVisitorName(AVisitorNameInfo const &, bool, AVisitorNameInfo::Style);
    Toshi::TLString GetFirstVisitorName(AVisitorNameInfo const &, bool);
    Toshi::TLString GetSecondVisitorName(const AVisitorNameInfo& name, bool male);
    Toshi::TLString GetVisitorLocationName(const AVisitorNameInfo& name, bool male);
    void AssignRandomVisitorName(AVisitorNameInfo& name, const AVisitorTypeInfo& typeInfo);
    void AssignRandomVisitorName(AVisitorNameInfo& name, bool male);
    void AppendNameWithTypePostfix(unsigned char type, Toshi::TWString& name);
};

class AAttachmentObject;

class PPropertyValue;

class AUnitDinosaur;

class AVisitorInterface : public AVisibleUnit
{
    friend class ASecurityCameraComponent;
    friend class ARoadPairInteractionNode;
    TOSHI_DECLARE_CLASS(AVisitorInterface)

public:
    virtual ~AVisitorInterface();
    friend class ARoadRestAddonInteraction;
    friend class AVisComponent;
    friend class AVisitorBehaviour;

public:
    enum VisitorFlags { };
    enum VisitorAttractionTypes { };
    enum VisitorDrive { };

    AVisitorInterface();
protected:
    virtual AAccessorTable* GetAccessorTable();
    static AAccessorTable* __stdcall StaticGetAccessorTable();
    void SetCash(unsigned int cash);
public:
    virtual bool IsSerialiseable();
    bool DoesVisitorWantToLeavePark();
    bool ConsiderLeavingPark();
    __declspec(dllexport) void SetVisitorFlag(VisitorFlags flag, bool set)
    {
        if (set != true)
        {
            m_usFlags &= ~flag;
        }
        else
        {
            m_usFlags |= flag;
        }
    }
    // In-class inline: the original never calls it out of line (TryToFindRoad).
    __declspec(dllexport) bool GetVisitorFlag(VisitorFlags flag) const
    {
        return (m_usFlags & flag) != 0;
    }
    void SetHasUmbrella(bool hasUmbrella);
    virtual void SetUnitIsAttached(bool attached);
    virtual int GetNumTraits() const;
    bool IsWanderingRandomly() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void DecrementDinoInterest()
    {
        if (m_ucDinoInterest > 0)
        {
            m_ucDinoInterest--;
        }
    }
    void IncrementDinoInterest();
    __declspec(dllexport) void SpendCash(int amount)
    {
        if (m_uiCash >= static_cast<unsigned int>(amount))
        {
            m_uiCash -= amount;
        }
        else
        {
            m_uiCash = 0;
        }
    }
    unsigned int GetExpectedPayment();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetExpectedPayment(unsigned int payment)
    {
        m_uiExpectedPayment = payment;
    }
    float GetVisitorDrive(VisitorDrive drive) const;
    float GetVisitorDriveThresholded(VisitorDrive drive, float threshold) const;
    AEQualities* GetDinoExperienceQualities();
    enum SouvenirType { };
    SouvenirType GetSouvenirType();
    unsigned int GetVisitorEntryFee() const;
    unsigned short GetFlags() const;
    unsigned int GetCash() const;
    AVisitorData::VisitorStates GetCurrentState() const;
    unsigned int GetCurrentIcon() const;
    AVisitorData::VisitorThoughts GetCurrentThought() const;
    bool IsInPanicState();
    bool IsRainingAndNeedUmbrella();
    bool DoesVisitorWantSafety();
    virtual bool CanCheckForSteerInteraction();
    bool IsOffRoad();
    void DecrementWanderRandomCount();
    bool IsIgnoringDinoAttractions() const;
    bool IsAnyDriveVeryHigh() const;
    virtual bool IsUnitDead() const;
    virtual bool IsUnitAttached() const;
    virtual bool IsUnitWaitingToDie() const;
    virtual bool HasBeenRescued();
    virtual bool SetRescued();
    virtual bool IsBeingRescued();
    virtual bool CanBeRescued();
    virtual bool IsWaitingToBeRescued();
    void ForceLeavePark();
    virtual bool ShowDetailsIfInfoState();
    bool IsVisitorMale() const;
    AVisitorTypeInfo& GetVisitorTypeInfo();
    const AExperienceModifiers* GetDinoExperienceModifiers() const;
    bool HasAttachment();
    virtual void HaveAssignedSteerInteraction();
    __declspec(dllexport) bool DoesHaveUmbrella() { return (m_usFlags & 0x20) != 0; }
    virtual float GetTrait(unsigned int trait) const;
    virtual void SetTrait(unsigned int trait, float value);
    bool IsOrderAllowed_DebugIncreaseDrives();
    bool IsOrderAllowed_DebugMakeSad();
    bool IsOrderAllowed_DebugMakeHappy();
    bool IsOrderAllowed_DebugKill();
    bool IsOrderAllowed_DebugScare();
    bool IsOrderAllowed_DinoCard();
    bool IsOrderAllowed_Passport();
    bool IsOrderAllowed_Guestbook();
    bool ExecuteOrder_DinoCard();
    bool ExecuteOrder_Guestbook();
    bool ExecuteOrder_Passport();
    bool ExecuteOrder_DebugMakeSad();
    bool IsOrderAllowed_Rescue();
    bool ExecuteOrder_Rescue();
    bool ExecuteOrder_DebugKill();
    bool ExecuteOrder_DebugScare();
    virtual void UnitHasEnteredBuilding(AUnit& building);
    void SetVisitorDrive(VisitorDrive drive, float value, AVisitorData::VisitorThoughts thought);
private:
    void UpdateStateThoughtIcon(AVisitorData::VisitorThoughts thought);
    const AVisitorCommentData& GetCommentDataForStateThought() const;
    void BreakOffAttachment();
    void RemoveAttachment(int animation);
    void AddAttachment(int animation, int unknown);
    void AddSouvenirAttachment(SouvenirType type);
    void AddUmbrellaAttachment();
protected:
    virtual void OnRenderChange(bool enabled);
private:
    void DebugPrintStats();
protected:
    void SetVisitorAnimBreakpoints();
    virtual void GetSceneGraphType(bool& isAnimated, int& type);
public:
    static bool __stdcall MatchIsLiveVisitor(AUnit* unit);
    static bool __stdcall MatchIsVisitor(AUnit* unit);
    static float __stdcall GetGuestbookWeightForIndex(int index);
    static const AVisitorCommentData& __stdcall GetCommentDataForIndex(int index);
    static void __stdcall ConvertIndexToStateThought(int index, AVisitorData::VisitorStates& state, AVisitorData::VisitorThoughts& thought);
    static int __stdcall ConvertStateThoughtToIndex(AVisitorData::VisitorStates state, AVisitorData::VisitorThoughts thought);
    static AVisitorAllTypes* __stdcall GetVisitorAllTypes();

private:
    void ChangeVisitorState(AVisitorData::VisitorStates state);
    bool HasUmbrellaAttachment();
    int GetCurrentAttachmentType();

protected:
    void IncreaseWanderRandomCount(int count);

private:

    /* 0x7C */ signed char m_cThought;
    /* 0x7D */ signed char m_cState;
    /* 0x7E */ unsigned char m_unk7E[0x2];
    /* 0x80 */ unsigned char m_ucIcon;
    /* 0x81 */ unsigned char m_ucWanderRandomCount;   // name: from DecrementWanderRandomCount
    /* 0x82 */ unsigned char m_ucType;
    /* 0x83 */ unsigned char m_ucExperienceModifierIndex; // name: string "ExperienceModifierIndex"
    /* 0x84 */ unsigned char m_ucMsgStyle;       // name: string "MsgStyle"
    /* 0x85 */ unsigned char m_ucStateCount;     // name: string "StateCount"
    /* 0x86 */ signed char m_cAttractionNum;     // name: string "AttractionNum"
    /* 0x87 */ unsigned char m_ucNumAestheticBoosts; // name: string "NumAestheticBoosts"
    /* 0x88 */ unsigned char m_ucIgnoreDinoTime; // name: string "IgnoreDinoTime"
    /* 0x89 */ unsigned char m_ucDinoInterest;
    /* 0x8A */ unsigned short m_usFlags;
    /* 0x8C */ float m_afDrive[6];
    /* 0xA4 */ unsigned int m_uiEntryFee;
    /* 0xA8 */ float m_fEntryTime;               // name: string "EntryTime"
    /* 0xAC */ unsigned int m_uiCash;
    /* 0xB0 */ unsigned int m_uiExpectedPayment;
    /* 0xB4 */ float m_fDinoCheckCount;          // name: string "DinoCheckCount"
    /* 0xB8 */ float m_fTimeThought;             // name: string "TimeThought"
    /* 0xBC */ float m_fTimeIcon;                // name: string "TimeIcon"
    /* 0xC0 */ float m_fTimeState;               // name: string "TimeState"
    /* 0xC4 */ unsigned int m_uiLastAttractionBuildingId; // name: string "LastAttractionBuildingId"
    /* 0xC8 */ float m_fUnkC8;
    /* 0xCC */ AEQualities m_oDinoExperience;
    /* 0xE0 */ AVisitorBehaviour m_oBehaviour;
    /* 0xE8 */ AVisitorNameInfo m_oName;
    /* 0xEB */ unsigned char m_unkEB[0x1];
    /* 0xEC */ AAttachmentObject* m_pAttachment;

    static AAccessorTable ms_oAccessorTable;
    static AVisitorAllTypes* sm_poAllTypes;
    static AMoveAnimationSet* sm_poWaitRescueAnims;
    static AUnitOrders* ms_poUnitOrders;
    static Toshi::TPCString sm_pAutoRescueFeature;
    static float sm_afStaticTraits[19];
    static int sm_aiCrowdChannels[4];
    static bool sm_bInitialisedTraits;
    static int sm_iDinoSteeringCount;
    static int sm_iCloseCrowdScore;
    static int sm_iFarCrowdScore;
    static int sm_iUmbrellaUpCount;
    static float sm_fUmbrellaTimeCount;
    static float sm_fDriveUpdateTime;
    static float sm_fOneSecondCount;
    static const int sm_ciMaxDinoSteeringCount = 20;
    static const int sm_ciHighDinoSteeringCount = 10;
    static const Toshi::TClass& sm_rDinoSteerClass;
    static const AVisitorGuestbookEntry ms_aThoughtComments[0x26];
    static const AVisitorGuestbookEntry ms_aStateComments[];

public:
    void GetVisitorStatusUmbrella(PPropertyValue& value);
    void GetVisitorStatusSouvenir(PPropertyValue& value);
    void GetVisitorStatusRescue(PPropertyValue& value);
    void GetVisitorSecurity(PPropertyValue& value);
    void GetNumDinoSpeciesSeen(PPropertyValue& value);
    void GetVisitorMoney(PPropertyValue& value);
    void GetVisitorNameAux(PPropertyValue& value);
    void GetVisitorType(PPropertyValue& value);
    void GetVisitorCommentAux(PPropertyValue& value);
    void GetVisitorDinoExp(PPropertyValue& value);

    static AUnitOrders* __stdcall StaticGetOrders();
    virtual AUnitOrders* GetOrders();

protected:
    static void __stdcall InsertOrders();

public:
    virtual void PostDeserialiseLink();

public:
    virtual void UnitExitPark();

public:
    virtual Toshi::TClass& GetSteerClass() const;

protected:
    static const Toshi::TClass& sm_rRoadSteerClass;
    static const ANamedAnimation sm_oHitBackAnim;

public:
    void SetDontRenderIcons(bool dontRender);

public:
    bool ExecuteOrder_DebugIncreaseDrives();
public:
    virtual void GetStats(AUnit::Statistic *, float *, unsigned int *, int) const;

public:
    virtual bool GetIconType(unsigned int &, Toshi::TVector3 &, int &, int &, AUnitIconNode &);

public:
    virtual void UnitHasExitedBuilding(AUnit &, AUnit::LeaveBuildingReason);

public:
    virtual void HurtUnit(float, AUnit::UnitHurtType, AUnit *);

public:
    virtual bool ChooseUnitToDie(AUnit *);

public:
    virtual void UndoChooseUnitToDie();

public:
    virtual void MakePanic(AUnit *);

public:
    virtual void StopPanic();

public:
    virtual bool SetBeingRescued();

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual void OnParkEmergencyModeChange(bool);

public:
    virtual void OnParkClosingChange(bool);

public:
    virtual void RoadPointInvalidated(ARoadPoint *);

protected:
    virtual void OnDestroy();

protected:
    virtual void Imp_UpdateControl(float);

protected:
    virtual Toshi::TLString Imp_GetScreenName() const;

public:
    virtual void LoadTraits();

protected:
    virtual float GetAutoWalkSpeedModifier();

protected:
    virtual float GetAutoRunSpeedModifier();

public:
    virtual void SetWaitToBeRescued(bool, bool, bool);

public:
    virtual void MoveVisitorToTerrain(Toshi::TVector2 &, bool);

protected:
    virtual void Initialise(unsigned char, unsigned int);

public:
    static void __stdcall DinoSlaughtered(AUnitDinosaur* dino);

public:
    static AVisitorInterface * __stdcall SpawnNewVisitor(unsigned int, int);

public:
    void ApplyATMEffect();

public:
    void VisitorRejectsBuildingAttraction(AVisComponent &);

public:
    void VisitorVisitedDinoAttractionBuilding(AVisComponent &);

public:
    void VisitorAcceptsBuildingAttraction(AVisComponent &, float);

private:
    void PlayVisitorSound(int);
    void CalculateBuildingRatings(AVisComponent &, float &, float &, AVisitorData::VisitorThoughts &, int, bool);
    float BuildingAffectVisitorSat(float, float);
    void BreakWaitRescue(bool);

public:
    static void __stdcall LeaveInGameState();
    void BuySouvenirType(SouvenirType, bool);
    bool ExecuteOrder_DebugMakeHappy();

private:
    int GetDinoAttractionStartLevel();

private:
    void SwitchToOffRoadSteering(bool);
    void MakeEmergencyPanic();

public:
    Toshi::TLString GetVisitorComment() const;
    void ChangeVisitorDrive(VisitorDrive, float, AVisitorData::VisitorThoughts);
    void SnapToNearestRoad();

private:
    void TryToFindRoad();

private:
    AVisitorData::VisitorThoughts GetPriorityThought(AVisitorData::VisitorThoughts, AVisitorData::VisitorThoughts);

public:
    static void __stdcall StaticUpdate(float);
    float GetVisitorSouvenirDesire();
    void VisitorSeenNewDinoEffect();
    void ApplyAestheticBoost(float);
    float ConsiderBuildingAttraction(AVisComponent &);
    float VisitorAcceptsDriveBuildingAttraction(AVisComponent &, VisitorDrive, float);
    float GetShortTimeInParkModifier();
    static float __stdcall GetCrowdNoiseScore();

private:
    AVisitorData::VisitorThoughts GetDriveStateThought(AVisitorData::VisitorThoughts);

public:
    Toshi::TLString GetVisitorName() const;

private:
    void PlayWaitRescueWave();

private:
    void ChangeThought(AVisitorData::VisitorThoughts thought);
};

#endif
