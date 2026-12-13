// AFrontEndState (SimJP.exe): the base of the front end's screen states.
#ifndef AFRONTENDSTATE_H
#define AFRONTENDSTATE_H

#include "ARootState.h"

class AFrontEndState : public ARootState
{
    TOSHI_DECLARE_CLASS(AFrontEndState)

public:
    AFrontEndState();
    virtual ~AFrontEndState();
};

#endif
