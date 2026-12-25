// AFlockDrive (SimJP.exe): the drive of a unit to stay with the flock.
#ifndef AFLOCKDRIVE_H
#define AFLOCKDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class AFlockDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AFlockDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    AFlockDrive();
    virtual ~AFlockDrive();
protected:
    virtual float Need(AActiveUnit const &);
};

#endif
