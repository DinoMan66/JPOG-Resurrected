// AInteriorPath (SimJP.exe): a path that units follow inside a building.
#ifndef AINTERIORPATH_H
#define AINTERIORPATH_H
#include "ARandVector.h"
#include "TObject.h"
#include "TManagedPtr.h"
#include "AInteriorNetworkNames.h"
#include "AUnitStaticData.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnit;
class AUnitProxy;
class AUnitBuilding;
class ASaveData;
class PProperties;

namespace Toshi { class TCString; class TSkeletonSequence; }

class AInteriorPathData : public AUnitStaticData
{
    TOSHI_DECLARE_CLASS(AInteriorPathData)

public:
    enum PathFlags { };
    enum { NUM_PATH_FLAGS = 13, NUM_PATH_HOOKS = 8 };

    AInteriorPathData();
    virtual ~AInteriorPathData();
    virtual void Create(AUnitBuilding& building, const PProperties* properties, int network, AInteriorNetworkNames::NetworkTypes type, int path,
                        int count);
    virtual const Toshi::TClass& GetPathClass();

    static const char* sm_szInteriorFlagNames[];

    /* 0x04 */ Toshi::TSkeletonSequence* m_pAnimation;
    /* 0x08 */ int m_iAnimation;             // names: function (SetAnimation), -1 for none
    /* 0x0C */ int m_iBone;
    /* 0x10 */ float m_fUserSpacing;          // seconds between two users. names: caller (AddUser, UpdateUser)
    /* 0x14 */ float m_fQueueSpacing;         // how far the next user in the queue stops before this one
    /* 0x18 */ unsigned short m_usFlags;
    /* 0x1A */ unsigned char m_ucMaxUsers;        // 0: no limit; name: guess (IsPathNumUsersFull)
    /* 0x1B */ signed char m_acNextPaths[8];      // name: caller (IsNetworkAllowed)
    /* 0x23 */ signed char m_cNumNextPaths;
    /* 0x24 */ signed char m_unk24;
    /* 0x25 */ signed char m_cEndExitIndex;
    /* 0x26 */ signed char m_cNetworkIndex;
    /* 0x27 */ signed char m_cAnimationIndex;     // building animation that gates the path, -1 for none; name: guess
    /* 0x28 */ signed char m_cAnimationPathCode;  // passed to the animation's CanPathUserEnter/Exit; name: guess
    /* 0x29 */ signed char m_cSharedPathIndex;    // -1, or the path in the same network that counts this one's users; name: guess
    /* 0x2C */ int m_iStartExitIndex;         // name: caller (AInteriorPath::Create links that exit to the path)
    /* 0x30 */ int m_iPathIndex;              // name: caller (AInteriorPath::Create)

protected:
    bool DoesHaveAnimation();
    void SetFlag(AInteriorPathData::PathFlags flag, bool enable);
    bool GetFlag(AInteriorPathData::PathFlags flag);

private:
    void SetNextPathList(char*);
    void SetAnimation(AUnitBuilding& building, const Toshi::TCString& animationName, const Toshi::TCString& boneName);
};

namespace Toshi { class TVector3; }

class AInteriorPath : public Toshi::TObject
{
public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AInteriorPath)

public:
    AInteriorPath();
    virtual ~AInteriorPath();

    class AUserData;

    // virtual functions in the original vtable order
    virtual void Create(AUnitBuilding& building, AInteriorPathData* data);      // 3

protected:
    virtual bool IsPathAllowed(AUnit& unit, AUserData& user);
    virtual bool IsPathEntryUnlocked(AUnit& unit, AUserData& user);
    virtual bool IsPathExitUnlocked(AUnit& unit, AUserData& user);
    virtual bool IsPathNonFull(AUnitBuilding& building);
    virtual bool IsPathSpaced(AUnit& unit, AUserData& user);
    virtual void UnitEnteredPath(AUnit& unit, AUserData& user);
    virtual void UnitExitedPath(AUnit& unit, AUserData& user);                  // 10
    virtual void UnitEnqueue(AUnit& unit, AUserData& user);
    virtual void UnitDequeue(AUnit& unit, AUserData& user);
    virtual void GetUserPosition(AUnitBuilding& building, AUnit& unit, AUserData& user, Toshi::TVector3& position, Toshi::TVector3& direction);

public:
    AInteriorNetworkNames::NetworkTypes GetNetworkType(class AUnitBuilding& building);
    int GetNetworkPathNumber(class AUnitBuilding& building);
    void RemoveUser(AUnitBuilding& building, AUnit& unit, AUserData& user);

protected:
    bool IsUserAtQueueHead(AUnit& unit);

private:
    bool IsPathStartAnimationUnlocked(AUnitBuilding& building, AUnit& unit);
    bool IsPathEndAnimationUnlocked(AUnitBuilding& building, AUnit& unit);

public:

public:
    class __declspec(dllexport) AUserData
    {
    public:
        /* 0x00 */ AInteriorPath* m_pCurrentPath;
        /* 0x04 */ float m_fTime;
        /* 0x08 */ float m_fSpecialTime;
        /* 0x0C */ signed char m_cSpecialState;
        // Where m_pCurrentPath is in the building, saved instead of the pointer (-1: no path). Set by Serialise, read by
        // PostDeserialiseLink.
        /* 0x0D */ signed char m_cNetworkIndex;
        /* 0x0E */ signed char m_cPathIndex;
        /* 0x0F */ unsigned char m_ucFlags;
        /* 0x10 */ unsigned short m_unk10;

    public:
        AUserData();
        bool Serialise(ASaveData& data, AUnitBuilding& building);
        bool Deserialise(ASaveData& data);
        void PostDeserialiseLink(AUnitBuilding& building);

    public:
        // In-class inline: the original never calls it out of line.
        float GetTime()
        {
            return m_fTime;
        }
        float GetSpecialTime();
        enum Flag { };
        void SetSpecialState(int state);
        int GetSpecialState();
        void SetSpecialTime(float time);
        void IncreaseSpecialTime(float time);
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
    // In-class inline: the original never calls it out of line (AUserData::Serialise reads the index directly).
    __declspec(dllexport) int GetNetworkIndex()
    {
        return m_pData->m_cNetworkIndex;
    }
    bool DoesHaveAnimation();
    int GetEndBuildingExitIndex();
    bool IsAnyNextPaths();
    float GetTimeToEnd(AUserData& user);
    float GetTimeFromStart(AUserData& user);

public:
    int GetNumUsers(AUnitBuilding& building);
    bool IsPathNumUsersFull(AUnitBuilding& building);
    void ModifyNumUsers(AUnitBuilding& building, int change);

private:
    static ARandVector<int> sm_oNextPathsRandVector;

protected:
    /* 0x04 */ AInteriorPathData* m_pData;
    /* 0x08 */ unsigned char m_ucNumUsers;
    /* 0x0C */ float m_fUserSpacedTime;
    /* 0x10 */ float m_fCurrentQueueStop;
    /* 0x14 */ Toshi::TManagedPtr<AUnitProxy> m_pQueueUnit;
private:
    void PathStartAnimation(AUnitBuilding &, AUnit &);
    void PathEndAnimation(AUnitBuilding &, AUnit &);

protected:
    void GetPathPosition(AUnitBuilding &, float, Toshi::TVector3 &, Toshi::TVector3 &, AUnit *, AUserData *);

public:
    void GetPathStartPosition(AUnitBuilding &, Toshi::TVector3 &, Toshi::TVector3 &);
    void GetPathMidPosition(AUnitBuilding& building, float time, Toshi::TVector3& position, Toshi::TVector3& direction);
    bool AcquireNextPath(AUnitBuilding& building, AUnit& unit, AUserData& user, AInteriorPath*& nextPath);
    bool IsPathAvailable(AUnitBuilding& building, AUnit& unit, AUserData& user);
    bool IsNetworkAllowed(AUnitBuilding& building, AUnit& unit, AUserData& user);
    AInteriorPath* GetLinkedBuildingPath(AUnitBuilding& building, AUnitBuilding& linkedBuilding);

public:
    void GetPathEndPosition(AUnitBuilding &, Toshi::TVector3 &, Toshi::TVector3 &);

private:
    void GetFakePathPosition(AUnitBuilding &, Toshi::TVector3 &, Toshi::TVector3 &);

protected:
    static void __stdcall RotateVectorForBuildingFacing(AUnitBuilding&, Toshi::TVector3&);

public:
    void QueueUser(AUnit& unit, AUserData& user);
};

#endif
