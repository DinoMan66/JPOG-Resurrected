// AMateDrive (SimJP.exe): the drive of a unit to mate.
#ifndef AMATEDRIVE_H
#define AMATEDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class AMateDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AMateDrive)

protected:
    virtual float Need(const AActiveUnit& unit);
    virtual float Avail(const AActiveUnit& unit);

public:
    AMateDrive();
    virtual ~AMateDrive();
};

#endif
