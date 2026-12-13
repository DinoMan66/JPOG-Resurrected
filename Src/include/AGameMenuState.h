// AGameMenuState (SimJP.exe): the menu shown during the game.
#ifndef AGAMEMENUSTATE_H
#define AGAMEMENUSTATE_H
#include "AMenuState.h"

using Toshi::TClass;
using Toshi::TObject;

class AGameMenuState : public AMenuState
{
    TOSHI_DECLARE_CLASS(AGameMenuState)

protected:
    virtual AMenuState::MenuPosition GetMenuPosition();
};

#endif
