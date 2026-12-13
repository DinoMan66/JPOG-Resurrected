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
    float GetRadius() const;
    void Set(float radius);

private:
    /* 0x08 */ float m_fRadius;

public:
    virtual ~APrimSphere();

public:
    virtual void GetBoundingSphere(Toshi::TSphere& sphere) const;
};

#endif
