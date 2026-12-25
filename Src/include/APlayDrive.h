// APlayDrive (SimJP.exe): the drive of a unit to play.
#ifndef APLAYDRIVE_H
#define APLAYDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class APlayDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(APlayDrive)

protected:
    virtual float Need(const AActiveUnit& unit);
    virtual float Avail(const AActiveUnit& unit);

public:
    APlayDrive();
    virtual ~APlayDrive();
};

#endif
