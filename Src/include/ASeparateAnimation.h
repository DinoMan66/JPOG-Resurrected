// ASeparateAnimation (SimJP.exe): an animation played on its own object.
#ifndef ASEPARATEANIMATION_H
#define ASEPARATEANIMATION_H
#include "ABuildingAnimation.h"
#include "TObject.h"
#include "TVector.h"
#include "AAnimatableObject.h"

class AAnimatableObject;

using Toshi::TClass;
using Toshi::TObject;

class ASeparateAnimation : public ABuildingAnimation
{
    TOSHI_DECLARE_CLASS(ASeparateAnimation)

public:
    ASeparateAnimation();
    virtual ~ASeparateAnimation();

public:
    AAnimatableObject* GetAnimatableObject();

private:
        /* 0x0C */ AAnimatableObject* m_pAnimatableObject;

public:
    void StopSeparateAnimation(int);

public:
    virtual void Stop();

public:
    void PlaySeparateAnimation(int, bool);

public:
    virtual void Play();

private:
    /* 0x10 */ ANamedAnimation m_aAnimations[2];     // name: caller (PlaySeparateAnimation)
    /* 0x28 */ unsigned int m_uiFlags;
    /* 0x2C */ Toshi::TVector3 m_oPosition;          // name: caller (AttachObject)
public:
    virtual void Update(float);

public:
    virtual void SetLightingNode(Toshi::TLightingNode *);

public:
    virtual void OnRenderChange(bool);

protected:
    virtual void Create(AUnitBuilding &, int, PProperties const *);

protected:
    void AttachObject(Toshi::TQuaternion const &, bool);
    void UpdateWindFacing();
};

#endif
