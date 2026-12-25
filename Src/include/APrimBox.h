// APrimBox (SimJP.exe): a box used for collision.
#ifndef APRIMBOX_H
#define APRIMBOX_H
#include "APrim.h"
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class APrimBox : public APrim
{
    TOSHI_DECLARE_CLASS(APrimBox)

public:
    APrimBox();
    __declspec(dllexport) APrimBox(const APrimBox& other) : APrim(other), m_oSide(other.m_oSide), m_oSideDiv2(other.m_oSideDiv2) {}
    APrimBox(const Toshi::TVector3& side);

public:
    const Toshi::TVector3& GetSideDiv2() const;
    const Toshi::TVector3& GetSide() const;

private:
    /* 0x08 */ Toshi::TVector3 m_oSide;
    /* 0x14 */ Toshi::TVector3 m_oSideDiv2;

public:
    virtual ~APrimBox();
public:
    virtual void GetBoundingSphere(Toshi::TSphere &) const;

public:
    void Set(const Toshi::TVector3& side);
};

#endif
