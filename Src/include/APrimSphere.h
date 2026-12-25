// APrimSphere (SimJP.exe): a sphere used for collision.
#ifndef APRIMSPHERE_H
#define APRIMSPHERE_H
#include "TVector.h"
#include "APrim.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class APrimSphere : public APrim
{
    TOSHI_DECLARE_CLASS(APrimSphere)

public:
    APrimSphere();
    APrimSphere(float radius);
    APrimSphere(const APrimSphere& other);
    __declspec(dllexport) float GetRadius() const { return m_fRadius; }
    void Set(float radius);

private:
    /* 0x08 */ float m_fRadius;

public:
    virtual ~APrimSphere();

public:
    virtual void GetBoundingSphere(Toshi::TSphere& sphere) const;
};

#endif
