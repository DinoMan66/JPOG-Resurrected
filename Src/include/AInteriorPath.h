// AInteriorPath (SimJP.exe): a path that units follow inside a building.
#ifndef AINTERIORPATH_H
#define AINTERIORPATH_H
#include "TObject.h"
#include "TManagedPtr.h"
#include "AInteriorNetworkNames.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnit;
class AUnitProxy;

struct AInteriorAnimation
{
    /* 0x00 */ unsigned char m_unk00[0x1C];
    /* 0x1C */ float m_fDuration;
};

struct AInteriorPathData : public Toshi::TObject
{
    /* 0x04 */ AInteriorAnimation* m_pAnimation;
    /* 0x08 */ unsigned char m_unk08[0x10];
    /* 0x18 */ unsigned short m_usFlags;
    /* 0x1A */ unsigned char m_unk1A[9];
    /* 0x23 */ signed char m_cNumNextPaths;
    /* 0x24 */ unsigned char m_unk24;
    /* 0x25 */ signed char m_cEndExitIndex;
    /* 0x26 */ signed char m_cNetworkIndex;
public:
    enum PathFlags { };

protected:
    bool DoesHaveAnimation();
    void SetFlag(AInteriorPathData::PathFlags flag, bool enable);
    bool GetFlag(AInteriorPathData::PathFlags flag);

    TOSHI_DECLARE_CLASS(AInteriorPathData)

public:
    virtual const Toshi::TClass& GetPathClass();

public:
    AInteriorPathData();
};

class ASaveData;
class AInteriorPath : public Toshi::TObject
{
public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AInteriorPath)

public:
    AInteriorNetworkNames::NetworkTypes GetNetworkType(class AUnitBuilding& building);

public:
    class AUserData
    {
    public:
        /* 0x00 */ AInteriorPath* m_pCurrentPath;
        /* 0x04 */ float m_fTime;
        /* 0x08 */ float m_fSpecialTime;
        /* 0x0C */ signed char m_cSpecialState;
        /* 0x0D */ unsigned char m_unk0D[2];
        /* 0x0F */ unsigned char m_ucFlags;

    public:
        float GetTime();
        float GetSpecialTime();
        enum Flag { };
        void SetSpecialState(int state);
        int GetSpecialState();
        void SetSpecialTime(float time);
        AInteriorPath* GetCurrentPath();
        void SetInitialPath(AInteriorPath* path);

    public:
        bool GetFlag(AInteriorPath::AUserData::Flag);

    public:
        void ClearFlag(AInteriorPath::AUserData::Flag);

    public:
        void SetFlag(AInteriorPath::AUserData::Flag);
    };

public:
    bool IsConnectedToLinkedBuilding();
    bool IsSmoothEnd();
    bool IsSmoothStart();
    bool IsExitInEmergency();
    bool IsDieAtEnd();
    bool IsPathOnGround();
    int GetNetworkIndex();
    bool DoesHaveAnimation();
    int GetEndBuildingExitIndex();
    bool IsAnyNextPaths();
    float GetTimeToEnd(AUserData& user);
    float GetTimeFromStart(AUserData& user);
protected:
    virtual void UnitDequeue(AUnit& unit, AUserData& user);
    virtual void UnitEnqueue(AUnit& unit, AUserData& user);
    virtual void UnitExitedPath(AUnit& unit, AUserData& user);
    virtual void UnitEnteredPath(AUnit& unit, AUserData& user);
    virtual bool IsPathExitUnlocked(AUnit& unit, AUserData& user);
    virtual bool IsPathEntryUnlocked(AUnit& unit, AUserData& user);
    virtual bool IsPathAllowed(AUnit& unit, AUserData& user);

private:
    /* 0x04 */ AInteriorPathData* m_pData;
    /* 0x08 */ unsigned char m_ucNumUsers;
    /* 0x0C */ float m_fUserSpacedTime;
    /* 0x10 */ float m_fCurrentQueueStop;
    /* 0x14 */ AUnitProxy* m_pQueueUnit;
};

#endif
