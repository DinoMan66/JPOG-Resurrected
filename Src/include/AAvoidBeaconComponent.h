// AAvoidBeaconComponent (SimJP.exe): the part of a beacon that scares animals away.
#ifndef AAVOIDBEACONCOMPONENT_H
#define AAVOIDBEACONCOMPONENT_H
#include "AUnitComponent.h"
#include "AAccessorTable.h"
#include "TNodeList.h"
#include "TObject.h"

class AAccessorTable;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class ASaveData;
class AAvoidanceBeconParticles;
class AUnitProxyNode;

class AAvoidBeaconComponent : public AUnitComponent
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AAvoidBeaconComponent)

public:
    virtual ~AAvoidBeaconComponent();

public:
    AAvoidBeaconComponent();

public:
    bool IsDamaged() const;
    void SetInstantRecharge(bool instant);

private:
    const bool& IsAnimationPlaying();

private:
    /* 0x10 */ bool m_bInstantRecharge;
    /* 0x11 */ unsigned char m_unk11[0x3];
    /* 0x14 */ int m_iState;
    /* 0x18 */ int m_iEmitState;
    /* 0x1C */ float m_fAvoidCheckTime;
    /* 0x20 */ float m_fTimer;
    /* 0x24 */ bool m_bAnimationPlaying;

public:
    void CanChangeResponseState(bool& visible, bool& enabled);

public:
    enum BeaconResponseState
    {
    };

    enum BeaconEmitState
    {
    };

private:
    bool IsBeaconState(const AAvoidBeaconComponent::BeaconResponseState& state);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsEmitState(const AAvoidBeaconComponent::BeaconEmitState& state)
    {
        return state == m_iEmitState;
    }

public:
    void GetUpkeepPerMonth(PPropertyValue& value);
    void GetResponseState(PPropertyValue& value);

public:
    static AAccessorTable* __stdcall StaticGetAccessorTable();

private:
    static AAccessorTable sm_oAccessorTable;

public:
    virtual AAccessorTable* GetAccessorTable();

private:
    /* 0x28 */ Toshi::TNodeList<AUnitProxyNode> m_oUnitsInRange;   // name: caller (IsDinosInRange)
    /* 0x38 */ Toshi::TNodeList<AUnitProxyNode> m_unk38;           // the second list of the cache
    /* 0x48 */ float m_unk48;

    static const Toshi::TCString sm_sAnimationName;

public:
    void ModifyResponseState(const PPropertyValue&);
    void GetPowerLeft(PPropertyValue&);
public:
    virtual void OnPostCreate();

public:
    virtual void PostDeserialiseLink();

public:
    virtual void Imp_UpdateControl(float);

private:
    bool IsDinosInRange();

private:
    AAvoidanceBeconParticles * FindBeconParticles();
    void RefreshUnitCache();
    float GetPowerLevel(BeaconEmitState const &, float const &);

private:
    void PlayEmitAnimation();
    void StopEmitAnimation();

public:
    void SetDamageLevel(float);
};

#endif
