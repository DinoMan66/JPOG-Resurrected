// ACommunicateDrive (SimJP.exe): the drive of a unit to communicate.
#ifndef ACOMMUNICATEDRIVE_H
#define ACOMMUNICATEDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class ACommunicateDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ACommunicateDrive)

protected:
    virtual float Need(const AActiveUnit& unit);
    virtual float Avail(const AActiveUnit& unit);

public:
    ACommunicateDrive();
    virtual ~ACommunicateDrive();
};

#endif
