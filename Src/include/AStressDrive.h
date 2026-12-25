// AStressDrive (SimJP.exe): the drive of a unit to calm down.
#ifndef ASTRESSDRIVE_H
#define ASTRESSDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class AStressDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AStressDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    AStressDrive();
    virtual ~AStressDrive();
protected:
    virtual float Need(AActiveUnit const &);
};

#endif
