// AFloatHudElement (SimJP.exe): a floating element of the heads-up display.
#ifndef AFLOATHUDELEMENT_H
#define AFLOATHUDELEMENT_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AFloatHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFloatHudElement)

public:
    virtual void SetSize(int width, int height);
    virtual void SetPosition(int x, int y);

protected:
    virtual void OnChangeVisibility(bool visible);
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual void Imp_Update(float deltaTime);

public:
    virtual void GetPosition(int& x, int& y) const;
};

#endif
