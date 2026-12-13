// AUnitOrdersState (SimJP.exe): the state that gives orders to a unit.
#ifndef AUNITORDERSSTATE_H
#define AUNITORDERSSTATE_H
#include "AMenuState.h"
#include "TObject.h"

class AGUIMenuItem;

using Toshi::TClass;
using Toshi::TObject;

class AUnitOrdersState : public AMenuState
{
    TOSHI_DECLARE_CLASS(AUnitOrdersState)

protected:
    virtual void DoMenuChange(AGUIMenuItem* item);
    virtual bool DoMenuPreCommand(AGUIMenuItem* item);

public:
    virtual void OnRemoval();

protected:
    virtual MenuPosition GetMenuPosition();
};

#endif
