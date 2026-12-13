// ABuildPlacementState (SimJP.exe): the state of placing a building.
#ifndef ABUILDPLACEMENTSTATE_H
#define ABUILDPLACEMENTSTATE_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ABuildPlacementState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABuildPlacementState)

protected:
    void MakeCursor();

public:
    virtual ~ABuildPlacementState();
};

#endif
