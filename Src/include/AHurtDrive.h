// AHurtDrive (SimJP.exe): the drive of a unit to recover from being hurt.
#ifndef AHURTDRIVE_H
#define AHURTDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class AHurtDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AHurtDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);
    virtual float Need(const AActiveUnit& unit);

public:
    AHurtDrive();
    virtual ~AHurtDrive();
};

#endif
