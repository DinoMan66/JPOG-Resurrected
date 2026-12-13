// AVisitorInterface (SimJP.exe): behaviour and state of a park visitor.
#ifndef AVISITORINTERFACE_H
#define AVISITORINTERFACE_H
#include "AExperienceModifierSet.h"
#include "TObject.h"
#include "TPString.h"
#include "AActiveUnit.h"
#include "AActionValues.h"

class AEQualities : public AQualities
{
public:
    AEQualities();
    virtual ~AEQualities();
    int GetNumDinoSpeciesSeen() const;
    bool HaveSeenDinoType(int type) const;
    void UpdateDinoTypeAsSeen(int type);

    enum ExpQualityComments { };
    ExpQualityComments GetCommentForDinoExp(const class AExperienceModifiers& modifiers) const;

private:
    float CalculateDinosaurExperience(const class AExperienceModifiers& modifiers, ExpQualityComments& comment) const;

public:

    /* 0x14 */ unsigned char m_unk14[8];

public:
    float GetDinosaurExperience(const class AExperienceModifiers& modifiers) const;
};

class AExperienceModifiers;
class AVisComponent;

struct AVisitorData
{
    enum VisitorStates { };
    enum VisitorThoughts { };

public:
    AVisitorData& operator=(AVisitorData const&);
};

class AAttachmentObjectTypeData;

class AVisitorTypeInfo
{
public:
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
    bool IsMale() const;

private:
    bool GetFlagConstant(AVisitorTypeInfo::FlagConstants flag) const;
};

struct AVisitorCommentData
{
    /* 0x00 */ float m_fWeight;
    /* 0x04 */ unsigned char m_unk04[0x1C];
};

using Toshi::TClass;
using Toshi::TObject;

class AVisitorAllTypes : public Toshi::TObject
{
public:
    AVisitorTypeInfo& GetTypeInfo(unsigned char type);
    const AExperienceModifiers* GetExperienceModifiersForType(int type);
public:
    unsigned char GetNumTypes();
    AAttachmentObjectTypeData* GetAttachmentTypeData(int index);

private:
    /* 0x04 */ unsigned char m_unk04[4];
    /* 0x08 */ int m_iNumTypes;
    /* 0x0C */ unsigned char m_unk0C[4];
    /* 0x10 */ AVisitorTypeInfo** m_ppTypeInfo;
    /* 0x14 */ unsigned char m_unk14[0x14];
    /* 0x28 */ AAttachmentObjectTypeData* m_apAttachmentTypeData[1];

    TOSHI_DECLARE_CLASS(AVisitorAllTypes)

public:
    AVisitorAllTypes();

private:
    /* 0x2C */ unsigned char m_unk2C[0xB8];
    /* 0xE4 */ AExperienceModifiers m_aExperienceModifiers[4];

private:
    void Create();

public:
    void CreateIfNeeded();
};

class AVisitorAnim
{
public:
    /* 0x00 */ unsigned char m_unk00[0x14];
    /* 0x14 */ int m_iAttachment;
};

class PPropertyValue;

class AVisitorInterface : public AVisibleUnit
{
    TOSHI_DECLARE_CLASS(AVisitorInterface)

public:
    enum VisitorFlags { };
    enum VisitorAttractionTypes { };
    enum VisitorDrive { };

    AVisitorInterface();
    void f685d10(AVisComponent* component);
protected:
    virtual AAccessorTable* GetAccessorTable();
    static AAccessorTable* __stdcall StaticGetAccessorTable();
    void SetCash(unsigned int cash);
public:
    virtual bool IsSerialiseable();
    bool DoesVisitorWantToLeavePark();
    void SetVisitorFlag(VisitorFlags flag, bool set);
    bool GetVisitorFlag(VisitorFlags flag) const;
    virtual int GetNumTraits() const;
    bool IsWanderingRandomly() const;
    void DecrementDinoInterest();
    void IncrementDinoInterest();
    void SpendCash(int amount);
    unsigned int GetExpectedPayment();
    void SetExpectedPayment(unsigned int payment);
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
    bool DoesHaveUmbrella();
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
    bool ExecuteOrder_DebugMakeSad();
private:
    void UpdateStateThoughtIcon(AVisitorData::VisitorThoughts thought);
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

    /* 0x7C */ signed char m_cThought;
    /* 0x7D */ signed char m_cState;
    /* 0x7E */ unsigned char m_unk7E[0x2];
    /* 0x80 */ unsigned char m_ucIcon;
    /* 0x81 */ unsigned char m_unk81[0x1];
    /* 0x82 */ unsigned char m_ucType;
    /* 0x83 */ unsigned char m_unk83[0x5];
    /* 0x88 */ unsigned char m_unk88;
    /* 0x89 */ unsigned char m_ucDinoInterest;
    /* 0x8A */ unsigned short m_usFlags;
    /* 0x8C */ float m_afDrive[6];
    /* 0xA4 */ unsigned int m_uiEntryFee;
    /* 0xA8 */ unsigned char m_unkA8[0x4];
    /* 0xAC */ unsigned int m_uiCash;
    /* 0xB0 */ unsigned int m_uiExpectedPayment;
    /* 0xB4 */ unsigned char m_unkB4[0x14];
    /* 0xC8 */ float m_fUnkC8;
    /* 0xCC */ AEQualities m_oDinoExperience;
    /* 0xE8 */ unsigned char m_unkE8[0x4];
    /* 0xEC */ AVisitorAnim* m_pVisitorAnim;

    static AAccessorTable ms_oAccessorTable;
    static AVisitorAllTypes* ms_pVisitorAllTypes;
    static const float ms_afTraits[19];
    static const AVisitorCommentData ms_aThoughtComments[0x26];
    static const AVisitorCommentData ms_aStateComments[];

public:
    void GetVisitorStatusUmbrella(PPropertyValue& value);
    void GetVisitorStatusSouvenir(PPropertyValue& value);
    void GetVisitorStatusRescue(PPropertyValue& value);
    void GetVisitorSecurity(PPropertyValue& value);
    void GetNumDinoSpeciesSeen(PPropertyValue& value);
    void GetVisitorMoney(PPropertyValue& value);

public:
    virtual void PostDeserialiseLink();

public:
    virtual void UnitExitPark();

public:
    virtual Toshi::TClass& GetSteerClass() const;

protected:
    static const Toshi::TClass& sm_rRoadSteerClass;

public:
    void SetDontRenderIcons(bool dontRender);

public:
    bool ExecuteOrder_DebugIncreaseDrives();
};

#endif
