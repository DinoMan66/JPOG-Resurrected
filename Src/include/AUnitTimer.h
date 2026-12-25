// AUnitTimer (SimJP.exe): a timer that runs for part of the life of a unit.
#ifndef AUNITTIMER_H
#define AUNITTIMER_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) AUnitTimer : public Toshi::TObject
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
#ifdef AUNITTIMER_CONSTRUCTOR_NOT_INLINED
    AUnitTimer();
#else
    AUnitTimer() : m_fTimerLife(0.0f) {}
#endif
    AUnitTimer(const AUnitTimer& other);
    AUnitTimer& operator=(const AUnitTimer& other);

public:
    void SetTimer(float const &);
};

#endif
