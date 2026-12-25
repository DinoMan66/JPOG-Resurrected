// AExhaustionDrive (SimJP.exe): the drive of a unit to rest when exhausted.
#ifndef AEXHAUSTIONDRIVE_H
#define AEXHAUSTIONDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class AExhaustionDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AExhaustionDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    AExhaustionDrive();
    virtual ~AExhaustionDrive();
protected:
    virtual float Need(AActiveUnit const &);
};

#endif
