// ALureDrive (SimJP.exe): the drive of a unit to follow a lure.
#ifndef ALUREDRIVE_H
#define ALUREDRIVE_H
#include "ADrive.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class ALureDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ALureDrive)

public:
    ALureDrive();

protected:
    virtual float Avail(const AActiveUnit& unit);

private:
    /* 0x1C */ float m_fAvail;

public:
    virtual ~ALureDrive();
protected:
    virtual float Need(AActiveUnit const &);
};

#endif
