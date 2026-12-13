// AFossilHuntRegion (SimJP.exe): one region of the fossil hunting map.
#ifndef AFOSSILHUNTREGION_H
#define AFOSSILHUNTREGION_H
#include "TObject.h"
#include "TNodeList.h"
#include "TPString.h"
#include "TLString.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntRegion : public Toshi::TObject, public Toshi::TNodeList<AFossilHuntRegion>::TNode
{
    TOSHI_DECLARE_CLASS(AFossilHuntRegion)

public:
    const Toshi::TVector2& GetPosition() const;

private:
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ Toshi::TLString m_oTitle;
    /* 0x18 */ Toshi::TVector2 m_oPosition;

public:
    Toshi::TLString GetTitle() const;
    Toshi::TPCString GetName() const;
};

#endif
