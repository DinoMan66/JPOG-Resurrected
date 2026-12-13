// AGeom (SimJP.exe): a collision primitive placed in space.
#ifndef AGEOM_H
#define AGEOM_H
#include "TObject.h"
#include "TVector.h"

namespace Toshi
{
class TPCString;
}
class APrim;
class ATransform;

using Toshi::TClass;
using Toshi::TObject;

class AGeom : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGeom)

public:
    const APrim* GetPrim() const;
    const ATransform& GetTransform() const;
    const Toshi::TVector3& GetTranslate() const;
    virtual void UpdateGeom();
    const Toshi::TPCString& GetName() const;

private:
    /* 0x04 */ APrim* m_pPrim;
    /* 0x08 */ const char* m_pName;
    /* 0x0C */ unsigned char m_aTransform[0x30];
    /* 0x3C */ Toshi::TVector3 m_oTranslate;
};

#endif
