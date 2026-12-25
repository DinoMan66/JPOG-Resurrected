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
    virtual void OnInsertion();
    virtual void OnRemoval();

protected:
    virtual bool ParentAllowed(ARootState& parent);

protected:
    static int sm_iFERefCount;     // front end states alive; the front end controller loads with the first
};

#endif
