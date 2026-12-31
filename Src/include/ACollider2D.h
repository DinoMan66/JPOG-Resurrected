// ACollider2D (SimJP.exe): a flat area bounded by points.
#ifndef ACOLLIDER2D_H
#define ACOLLIDER2D_H
#include "TObject.h"
#include "TVector.h"

// One side of the box (name: guess, from CreateBoundingBox)
class ACollider2DLine
{
public:
    /* 0x00 */ Toshi::TVector2 m_oStart;
    /* 0x08 */ Toshi::TVector2 m_oEnd;
};

using Toshi::TClass;
using Toshi::TObject;

class ACollider2D : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ACollider2D)

public:
    void CreateBoundingBox(Toshi::TVector2* points);
    void CreateBoundingBox(const Toshi::TVector2& position, const Toshi::TVector2& direction, const float& width, const float& length);    // names: guess
    bool IsInsideBox(const Toshi::TVector2& position, const float& margin, const Toshi::TVector2& offset);

    /* 0x04 */ ACollider2DLine m_aLines[4];

    __declspec(dllexport) const Toshi::TVector2& GetPosition(const int& index) { return m_aLines[index].m_oStart; }
    void Debug_DrawCollisionObject(const Toshi::TVector3& offset);

public:
    ACollider2D();
    virtual ~ACollider2D();
};

#endif
