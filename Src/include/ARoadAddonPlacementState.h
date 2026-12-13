// ARoadAddonPlacementState (SimJP.exe): the state of placing something along a road.
#ifndef AROADADDONPLACEMENTSTATE_H
#define AROADADDONPLACEMENTSTATE_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ARoadAddonPlacementState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadAddonPlacementState)

protected:
    virtual void RotateThing(int direction);
    virtual bool CanRotateThing();
};

#endif
