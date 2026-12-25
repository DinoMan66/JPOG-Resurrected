// AInteriorSpecialPath and AInteriorAnimatingPath (SimJP.exe): paths inside a building that a component controls or that play an animation.
#ifndef AINTERIORANIMATINGPATH_H
#define AINTERIORANIMATINGPATH_H
#include "AInteriorAnimatingPathData.h"
#include "AInteriorPath.h"
#include "AUnit.h"
#include "AUnitComponent.h"
#include "TManagedPtr.h"
#include "TObject.h"
#include "TQList.h"

using Toshi::TClass;
using Toshi::TObject;

class AInteriorSpecialPath : public AInteriorPath
{
    TOSHI_DECLARE_CLASS(AInteriorSpecialPath)

public:
    AInteriorSpecialPath();
    virtual ~AInteriorSpecialPath();
    virtual void Create(AUnitBuilding& building, AInteriorPathData* data);

protected:
    virtual bool IsPathAllowed(AUnit& unit, AInteriorPath::AUserData& user);
    virtual bool IsPathEntryUnlocked(AUnit& unit, AInteriorPath::AUserData& user);
    virtual bool IsPathExitUnlocked(AUnit& unit, AInteriorPath::AUserData& user);
    virtual void UnitEnteredPath(AUnit& unit, AInteriorPath::AUserData& user);
    virtual void UnitExitedPath(AUnit& unit, AInteriorPath::AUserData& user);
    virtual void UnitEnqueue(AUnit& unit, AInteriorPath::AUserData& user);
    virtual void UnitDequeue(AUnit& unit, AInteriorPath::AUserData& user);
    AUnitComponent* GetComponent();

    /* 0x18 */ Toshi::TManagedPtr<AUnitProxy> m_oBuilding;
    /* 0x1C */ float m_fExitTime;            // name: caller (IsPathExitUnlocked)
};

class AInteriorAnimatingPath : public AInteriorSpecialPath
{
    TOSHI_DECLARE_CLASS(AInteriorAnimatingPath)

public:
    AInteriorAnimatingPath();
    virtual ~AInteriorAnimatingPath();
    virtual void Create(AUnitBuilding& building, AInteriorPathData* data);

protected:
    virtual void UnitDequeue(AUnit& unit, AInteriorPath::AUserData& data);
    virtual void UnitEnqueue(AUnit& unit, AInteriorPath::AUserData& data);
    virtual bool IsPathExitUnlocked(AUnit& unit, AInteriorPath::AUserData& user);
    virtual void UnitEnteredPath(AUnit& unit, AInteriorPath::AUserData& user);
    virtual void UnitExitedPath(AUnit& unit, AInteriorPath::AUserData& user);
    virtual void GetUserPosition(AUnitBuilding& building, AUnit& unit, AInteriorPath::AUserData& user, Toshi::TVector3& position,
                                 Toshi::TVector3& direction);

public:
    enum UserState
    {
        USERSTATE_FORCE_DWORD = 0x7FFFFFFF
    };

    // An animation that a unit is playing
    class AAnimationItemRef : public Toshi::TQList<AAnimationItemRef>::TNode
    {
    public:
        ~AAnimationItemRef() {}

        /* 0x08 */ AInteriorAnimatingPathData::AAnimationItem* m_pItem;
        /* 0x0C */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
    };

private:
    UserState GetUserState(AInteriorPath::AUserData& data);
    void SetUserState(AInteriorPath::AUserData& user, UserState state);
    bool StopAnimPlaying(AUnit& unit, AAnimationItemRef* reference);
    bool CheckIfAnimPlaying(AUnit& unit);
    AAnimationItemRef* FindAnimationItemRef(AUnit& unit);
    AInteriorAnimatingPathData::AAnimationItem* ChooseAnimationItem(Toshi::TQList<AInteriorAnimatingPathData::AAnimationItem>& items,
                                                                    AUnitComponent::AUserAestheticState state);
    void CheckForPlayingAnimation(AUnit& unit, AInteriorPath::AUserData& user, Toshi::TQList<AInteriorAnimatingPathData::AAnimationItem>& items,
                                  float probability);
    bool UpdateUserState(AUnit& unit, AInteriorPath::AUserData& user);
    void SetTurnTranslate(bool starting, bool atHead, AUnitBuilding& building, float time, float specialTime, Toshi::TVector3& position,
                          Toshi::TVector3& direction);

    /* 0x20 */ Toshi::TQList<AAnimationItemRef> m_oAnimationRefs;
    /* 0x28 */ UserState m_eState;
    /* 0x2C */ signed char m_cFacing;
};

#endif
