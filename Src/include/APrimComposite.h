// APrimComposite (SimJP.exe): a primitive made of other primitives.
#ifndef APRIMCOMPOSITE_H
#define APRIMCOMPOSITE_H
#include "APrim.h"
#include "ATransform.h"
#include "TArray.h"
#include "TVector.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class APrimComposite : public APrim
{
    TOSHI_DECLARE_CLASS(APrimComposite)

public:
    struct Child
    {
        Child();

        /* 0x00 */ APrim* m_pPrim;
        /* 0x04 */ ATransform m_oTransform;
    };

public:
    __declspec(dllexport) APrimComposite() : APrim(PRIMTYPE_COMPOSITE), m_aoChildren(10) {}
    __declspec(dllexport) virtual ~APrimComposite() {}
    int GetChildCount() const;

private:
    /* 0x08 */ Toshi::TArray<Child> m_aoChildren;
public:
    const Child& GetChild(int index) const;

public:
    virtual void GetBoundingSphere(Toshi::TSphere& sphere) const;
};

#endif
