// ADeadDrive (SimJP.exe): the drive of a unit to stay dead.
#ifndef ADEADDRIVE_H
#define ADEADDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADeadDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ADeadDrive)

protected:
    virtual float Need(const AActiveUnit& unit);
    virtual float Avail(const AActiveUnit& unit);

public:
    ADeadDrive();
    virtual ~ADeadDrive();
};

#endif
