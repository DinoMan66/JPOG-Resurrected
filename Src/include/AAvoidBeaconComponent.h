// AAvoidBeaconComponent (SimJP.exe): the part of a beacon that scares animals away.
#ifndef AAVOIDBEACONCOMPONENT_H
#define AAVOIDBEACONCOMPONENT_H
#include "AAccessorTable.h"
#include "TObject.h"

class AAccessorTable;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class ASaveData;
class AAvoidBeaconComponent : public Toshi::TObject
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AAvoidBeaconComponent)

public:
    bool IsDamaged() const;
    void SetInstantRecharge(bool instant);

private:
    const bool& IsAnimationPlaying();

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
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
    bool IsEmitState(const AAvoidBeaconComponent::BeaconEmitState& state);

public:
    void GetUpkeepPerMonth(PPropertyValue& value);
    void GetResponseState(PPropertyValue& value);

public:
    static AAccessorTable* __stdcall StaticGetAccessorTable();

private:
    static AAccessorTable sm_oAccessorTable;

public:
    virtual AAccessorTable* GetAccessorTable();
};

#endif
