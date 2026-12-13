// AStartMenuState (SimJP.exe): the start menu.
#ifndef ASTARTMENUSTATE_H
#define ASTARTMENUSTATE_H
#include "AMenuState.h"
#include "TObject.h"

class AGUIMenuItem;

using Toshi::TClass;
using Toshi::TObject;

class AStartMenuState : public AMenuState
{
    TOSHI_DECLARE_CLASS(AStartMenuState)

public:
    static void GenerateDebugMenu();

protected:
    virtual void DoMenuChange(AGUIMenuItem* item);

public:
    virtual void OnDeactivate();

protected:
    virtual MenuPosition GetMenuPosition();
};

#endif
