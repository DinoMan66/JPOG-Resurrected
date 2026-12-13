// APrimCapsule (SimJP.exe): a capsule collision primitive.
#ifndef APRIMCAPSULE_H
#define APRIMCAPSULE_H
#include "APrim.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class APrimCapsule : public APrim
{
    TOSHI_DECLARE_CLASS(APrimCapsule)

public:
    float GetLengthDiv2() const;
    float GetLength() const;
    float GetRadius() const;
    void SetLength(float length);
    void SetRadius(float radius);

private:
    /* 0x08 */ float m_fRadius;
    /* 0x0C */ float m_fLength;

public:
    void Set(float height, float radius);

public:
    virtual ~APrimCapsule();
};

#endif
