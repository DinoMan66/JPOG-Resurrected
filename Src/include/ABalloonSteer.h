// ABalloonSteer (SimJP.exe): the steering of the park balloon.
#ifndef ABALLOONSTEER_H
#define ABALLOONSTEER_H
#include "AHelicopterSteer.h"

using Toshi::TClass;
using Toshi::TObject;

class ABalloonSteer : public AHelicopterSteer
{
    TOSHI_DECLARE_CLASS(ABalloonSteer)

public:
    virtual ~ABalloonSteer();

public:
    ABalloonSteer();

public:
    __declspec(dllexport) float GetSwayModifier() const
    {
        return m_fSwayModifier;
    }

protected:
    virtual float GetRadius() const;
    virtual float GetMaxHeight() const;
    virtual float GetMinHeight() const;
    virtual bool Imp_HasArrived() const;

private:
    /* 0x330 */ bool m_bArrived;
    /* 0x331 */ unsigned char m_unk331[3];
    /* 0x334 */ Toshi::TVector3 m_oPoint1;
    /* 0x340 */ Toshi::TVector3 m_oPoint2;
    /* 0x34C */ float m_fSwayModifier;

protected:
    virtual bool Imp_Command_StandStill();

public:
    void Command_Takeoff(const Toshi::TVector3& point);
    void Command_Land(const Toshi::TVector3& point);
    /* 0x350 */ float m_fArrivalDist;

public:
    virtual bool Serialise(ASaveData& data, AUnit& unit, int version);
    virtual bool Deserialise(ASaveData& data, AUnit& unit, int version);
protected:
    virtual bool Imp_Update(float);

protected:
    virtual bool Imp_SetPosition(Toshi::TVector3 const &);
};

#endif
