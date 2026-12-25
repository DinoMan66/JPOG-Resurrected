// AServoMotor (SimJP.exe): the motor sound of a powered unit.
#ifndef ASERVOMOTOR_H
#define ASERVOMOTOR_H
#include "TVector.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AServoMotor : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AServoMotor)

public:
    virtual ~AServoMotor();

public:
    void CreateSound(const Toshi::TVector3& position);
    AServoMotor();
    void SetMinSpeedTolerance(const float& value);
    void SetPitchScale(const float& value);
    void SetBasePitchLevel(const float& value);
    void SetMaxPitchLevel(const float& value);
    void SetMinPitchLevel(const float& value);
    const int& GetSoundChannel();

private:
    bool SoundPlaying();

private:
    /* 0x04 */ int m_iSoundChannel;
    /* 0x08 */ float m_fBasePitchLevel;
    /* 0x0C */ float m_fMinPitchLevel;
    /* 0x10 */ float m_fMaxPitchLevel;
    /* 0x14 */ float m_fPitchScale;
    /* 0x18 */ float m_fVolume;
    /* 0x1C */ bool m_bUnk1C;
    /* 0x1D */ unsigned char m_unk1D[3];
    /* 0x20 */ float m_fMinSpeedTolerance;

public:
    void DestroySound();

public:
    void SetMotorSpeed(float const &);

public:
    void SetVolume(const float& volume);
};

#endif
