// ABehavoirSimLOD (SimJP.exe): the simplest level of detail for behaviour.
#ifndef ABEHAVOIRSIMLOD_H
#define ABEHAVOIRSIMLOD_H
#include "TCString.h"
#include "TObject.h"

class AActiveUnit;

class ADrivesEnumeration
{
public:
    enum DRIVES_ENUMERATION { };

public:
    static unsigned int __stdcall GetLocaleID(unsigned char drive);
    static const Toshi::TWString& __stdcall GetName(unsigned char drive);
    static unsigned int ms_auiLocaleIDs[];
    static Toshi::TWString ms_aoNames[];

public:
    virtual ~ADrivesEnumeration();
};

using Toshi::TClass;
using Toshi::TObject;

class ABehavoirSimLOD : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABehavoirSimLOD)

public:
    virtual void UpdateBehaviour(AActiveUnit* unit, ADrivesEnumeration::DRIVES_ENUMERATION drive, float deltaTime);

public:
    ABehavoirSimLOD();
    virtual ~ABehavoirSimLOD();
};

#endif
