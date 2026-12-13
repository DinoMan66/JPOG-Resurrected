// ACollider2D (SimJP.exe): a flat area bounded by points.
#ifndef ACOLLIDER2D_H
#define ACOLLIDER2D_H
#include "TObject.h"
#include "TVector.h"

class ACollider2DPoint
{
public:
    /* 0x00 */ Toshi::TVector2 m_oPosition;
    /* 0x08 */ unsigned char m_unk08[8];
};

using Toshi::TClass;
using Toshi::TObject;

class ACollider2D : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ACollider2D)

public:
    /* 0x04 */ ACollider2DPoint m_aPoints[4];

    const Toshi::TVector2& GetPosition(const int& index);
    void Debug_DrawCollisionObject(const Toshi::TVector3& offset);

public:
    ACollider2D();
    virtual ~ACollider2D();
};

#endif
