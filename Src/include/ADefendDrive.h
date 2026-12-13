// ADefendDrive (SimJP.exe): the urge to defend.
#ifndef ADEFENDDRIVE_H
#define ADEFENDDRIVE_H
#include "ADrive.h"
#include "TObject.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADefendDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ADefendDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);
    virtual float Need(const AActiveUnit& unit);

public:
    ADefendDrive();
    virtual ~ADefendDrive();
};

#endif
