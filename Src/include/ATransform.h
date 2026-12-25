// ATransform (SimJP.exe): rotation and translation of a collision primitive.
#ifndef ATRANSFORM_H
#define ATRANSFORM_H
#include "TVector.h"

class ATransform
{
public:
    ATransform() {}
    ATransform(const ATransform& other);
    ATransform(const ATransform& parent, const ATransform& local);

    const Toshi::TVector3& GetTranslate() const { return m_oTranslate; }

    // Not exported; names unknown (called by AGeom's setters and assignment).
    void f64cd20(const Toshi::TMatrix44& matrix);
    void f64cc00(const ATransform& other);
    void f64f4c0(const ATransform& other);
    void f64f4a0(const Toshi::TVector3& translate);

private:
    /* 0x00 */ unsigned char m_unk00[0x30];
    /* 0x30 */ Toshi::TVector3 m_oTranslate;
    /* 0x3C */ int m_unk3C;
};

// the transform a geom starts with (probably the identity)
extern const ATransform g_8b09c0;

#endif
