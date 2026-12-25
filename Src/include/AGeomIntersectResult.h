// AGeomIntersectResult (SimJP.exe): where two collision shapes touch.
#ifndef AGEOMINTERSECTRESULT_H
#define AGEOMINTERSECTRESULT_H
#include "APrimIntersectResult.h"
#include "TNodeList.h"
#include "TObject.h"

class AGeom;

using Toshi::TClass;
using Toshi::TObject;

// a class-level export: the original exports the implicit copy constructor (0x5214c0) and the
// destructor, which has no vptr store of its own (no declared destructor)
class __declspec(dllexport) AGeomIntersectResult : public Toshi::TObject, public APrimIntersectResult,
                             public Toshi::TNodeList<AGeomIntersectResult>::TNode
{
    TOSHI_DECLARE_CLASS(AGeomIntersectResult)

public:
    // inline: CreateObject repeats the constructor
    AGeomIntersectResult() {}
    void Reset()
    {
        m_pGeomA = 0;
        m_pGeomB = 0;
        RemoveAllContacts();
    }
    const AGeom* GetGeomB() const;
    const AGeom* GetGeomA() const;

private:
    /* 0x28 */ const AGeom* m_pGeomA;
    /* 0x2C */ const AGeom* m_pGeomB;

public:
    void Set(const AGeom* geomA, const AGeom* geomB);
};

#endif
