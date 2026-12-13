// AWallLayingState (SimJP.exe): the state in which the player lays walls and fences.
#ifndef AWALLLAYINGSTATE_H
#define AWALLLAYINGSTATE_H
#include "AGameState.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AWallLayingState : public AGameState
{
    TOSHI_DECLARE_CLASS(AWallLayingState)

public:
    virtual void Render();

private:
    void DrawCost(int x, int y);
    void GetCurSelectedAddonNode();

public:
    virtual void OnRemoval();
};

#endif
