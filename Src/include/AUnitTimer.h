// AUnitTimer (SimJP.exe): a timer that runs for part of the life of a unit.
#ifndef AUNITTIMER_H
#define AUNITTIMER_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitTimer : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitTimer)

public:
    float GetTimerLife();
    float GetTimerStart();
    bool IsTimerUp();

    friend class AUnitTimers;

private:
    /* 0x04 */ float m_fTimerLife;
    /* 0x08 */ float m_fTimerStart;

public:
    AUnitTimer& operator=(const AUnitTimer& other);
};

#endif
