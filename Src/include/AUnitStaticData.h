// AUnitStaticData (SimJP.exe): the fixed data of a unit type.
#ifndef AUNITSTATICDATA_H
#define AUNITSTATICDATA_H
#include "TObject.h"

class PProperties;

using Toshi::TClass;
using Toshi::TObject;

class AUnitStaticData : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitStaticData)

public:
    virtual void Initialise(const PProperties* properties);

    /* 0x04 */ int m_iCapacity;
    /* 0x08 */ int m_iMaxHealth;

public:
    AUnitStaticData();
    virtual ~AUnitStaticData();
};

#endif
