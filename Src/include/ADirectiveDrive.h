// ADirectiveDrive (SimJP.exe): the urge to follow a directive.
#ifndef ADIRECTIVEDRIVE_H
#define ADIRECTIVEDRIVE_H
#include "ADrive.h"
#include "TObject.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADirectiveDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ADirectiveDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);
    virtual float Need(const AActiveUnit& unit);

public:
    ADirectiveDrive();
    virtual ~ADirectiveDrive();
};

#endif
