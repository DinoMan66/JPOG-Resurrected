// APrimIntersectResult (SimJP.exe): the contacts found between two primitives.
// Its vtable is seen inside AGeomIntersectResult (export "??_7AGeomIntersectResult@@6BAPrimIntersectResult@@@").
#ifndef APRIMINTERSECTRESULT_H
#define APRIMINTERSECTRESULT_H
#include "TArray.h"
#include "TVector.h"

class APrimIntersectResult
{
public:
    // name: guess. 0x1C bytes (the array copies 7 dwords per element). The element is not plain data: TArray<Contact>'s
    // new[] tests the result before an (empty) construction loop and its delete[] keeps the doubled null test (0x521660),
    // as for APrimComposite::Child. Two vectors and a float is a guess at the split; the members carry their offsets.
    struct Contact
    {
        /* 0x00 */ Toshi::TVector3 m_unk00;
        /* 0x0C */ Toshi::TVector3 m_unk0C;
        /* 0x18 */ float m_unk18;
    };

    APrimIntersectResult() : m_oContacts(10) {}
    virtual ~APrimIntersectResult() {}

    // name: guess
    void RemoveAllContacts() { m_oContacts.SetCount(0); }
    Toshi::TArray<Contact>& GetContacts() { return m_oContacts; }       // name: guess (AWorldCamera::GetCollisionOffset)

private:
    // a byte: the exported copy constructor of AGeomIntersectResult (0x5214c0) copies one byte here
    /* 0x04 */ bool m_bUnk04;
    /* 0x08 */ Toshi::TArray<Contact> m_oContacts;
};

#endif
