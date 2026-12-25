// AFrontEndMovieState (SimJP.exe): the front end movie.
#ifndef AFRONTENDMOVIESTATE_H
#define AFRONTENDMOVIESTATE_H
#include "AFrontEndDialogState.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AFrontEndMovieState : public AFrontEndDialogState
{
    TOSHI_DECLARE_CLASS(AFrontEndMovieState)

public:
    virtual void Render();

public:
    virtual void OnRemoval();

public:
    AFrontEndMovieState();
    virtual ~AFrontEndMovieState();

private:
    /* 0x50 */ float m_fUnk50; // not recovered yet (OnActivate sets 10)
public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();
};

#endif
