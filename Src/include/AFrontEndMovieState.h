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
};

#endif
