// APrim (SimJP.exe): a collision primitive.
#ifndef APRIM_H
#define APRIM_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class APrim : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APrim)

public:
    enum PrimType
    {
    };

    __declspec(dllexport) PrimType GetPrimType() const { return m_ePrimType; }

private:
    /* 0x04 */ PrimType m_ePrimType;

public:
    virtual ~APrim();

public:
    APrim(const APrim& other);

protected:
    APrim(PrimType type);
};

#endif
