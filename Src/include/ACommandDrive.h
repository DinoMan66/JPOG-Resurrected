// ACommandDrive (SimJP.exe): the drive of a unit to obey a command.
#ifndef ACOMMANDDRIVE_H
#define ACOMMANDDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class ACommandDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ACommandDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);
    virtual float Need(const AActiveUnit& unit);

public:
    ACommandDrive();
    virtual ~ACommandDrive();
};

#endif
