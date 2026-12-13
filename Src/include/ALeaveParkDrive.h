// ALeaveParkDrive (SimJP.exe): the urge to leave the park.
#ifndef ALEAVEPARKDRIVE_H
#define ALEAVEPARKDRIVE_H
#include "ADrive.h"
#include "TObject.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class ALeaveParkDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ALeaveParkDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);
    virtual float Need(const AActiveUnit& unit);

public:
    ALeaveParkDrive();
    virtual ~ALeaveParkDrive();
};

#endif
