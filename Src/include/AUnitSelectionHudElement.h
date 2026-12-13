// AUnitSelectionHudElement (SimJP.exe): the heads-up display of the selected unit.
#ifndef AUNITSELECTIONHUDELEMENT_H
#define AUNITSELECTIONHUDELEMENT_H
#include "AUnitSelection.h"
#include "TObject.h"
#include "TViewport.h"

#include "TGUIRectangle.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitSelectionHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitSelectionHudElement)

public:
    virtual void SetSize(int width, int height);
    virtual void SetPosition(int x, int y);
    virtual int GetHeight() const;
    virtual int GetWidth() const;

public:
    virtual void GetPosition(int& x, int& y) const;
    virtual void GetBBox(Toshi::TGUIRectangle& rect) const;

protected:
    virtual bool OnWorldRender(Toshi::TViewport* viewport, Toshi::TViewport::RenderEvent* event);

public:
    /* 0x04 */ unsigned char m_unk04[0x34];
    /* 0x38 */ Toshi::TListener<AUnitSelectionHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent> m_oUnitSelectionListener;
    Toshi::TListener<AUnitSelectionHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent>& GetUnitSelectionListener();
};

#endif
