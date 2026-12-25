// ASleepDrive (SimJP.exe): the drive of a unit to sleep.
#ifndef ASLEEPDRIVE_H
#define ASLEEPDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class ASleepDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ASleepDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    ASleepDrive();
    virtual ~ASleepDrive();
protected:
    virtual float Need(AActiveUnit const &);
};

#endif
