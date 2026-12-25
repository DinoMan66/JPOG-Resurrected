// AMiniGameFollowCamera (SimJP.exe): the follow camera used in the mini games.
#ifndef AMINIGAMEFOLLOWCAMERA_H
#define AMINIGAMEFOLLOWCAMERA_H
#include "AFollowCamera.h"

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) AMiniGameFollowCamera : public AFollowCamera
{
    TOSHI_DECLARE_CLASS(AMiniGameFollowCamera)

public:
    virtual const ACamera& operator=(const ACamera& other);
    AMiniGameFollowCamera();
    virtual float ConstDefaultPitch() const;
    virtual float ConstMinDistance() const;

protected:
    virtual float ConstMaxAltitude() const;
    virtual float ConstMinAltitude() const;

public:
    virtual float ConstMaxDistance() const;

public:
    virtual float ConstMaxPitch() const;

public:
    virtual float ConstMinPitch() const;

public:
    virtual ~AMiniGameFollowCamera();

public:
    void SetExtraDist(float extraDist);

private:
    /* 0x3F0 */ float m_fExtraDist;
public:
    virtual bool OnUpdate(float);

public:
    virtual float GetDesiredDist() const;

public:
    void ClearInterpolateFlag();
};

#endif
