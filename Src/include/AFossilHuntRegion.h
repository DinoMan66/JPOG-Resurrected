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
    AFossilHuntRegion();
    virtual ~AFossilHuntRegion();
    __declspec(dllexport) const Toshi::TVector2& GetPosition() const
    {
        return m_oPosition;
    }

protected:
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ Toshi::TLString m_oTitle;
    /* 0x18 */ Toshi::TVector2 m_oPosition;

public:
    __declspec(dllexport) Toshi::TLString GetTitle() const
    {
        return m_oTitle;
    }
    __declspec(dllexport) Toshi::TPCString GetName() const
    {
        return m_oName;
    }

public:
    static void __stdcall ConvertTextureName(Toshi::TCString& name);
};

#endif
