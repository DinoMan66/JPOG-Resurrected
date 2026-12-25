// AFleeDrive (SimJP.exe): the drive of a unit to flee.
#ifndef AFLEEDRIVE_H
#define AFLEEDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class AFleeDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AFleeDrive)

protected:
    virtual float Need(const AActiveUnit& unit);
    virtual float Avail(const AActiveUnit& unit);

public:
    AFleeDrive();
    virtual ~AFleeDrive();
};

#endif
