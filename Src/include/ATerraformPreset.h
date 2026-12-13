// ATerraformPreset (SimJP.exe): a ready made terrain shape.
#ifndef ATERRAFORMPRESET_H
#define ATERRAFORMPRESET_H
#include "AScrollingState.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ATerraformPreset : public AScrollingState
{
    TOSHI_DECLARE_CLASS(ATerraformPreset)

public:
    virtual void Render();

public:
    virtual void OnDeactivate();
};

#endif
