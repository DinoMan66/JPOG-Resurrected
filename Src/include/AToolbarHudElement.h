// AToolbarHudElement (SimJP.exe): the toolbar of the HUD.
#ifndef ATOOLBARHUDELEMENT_H
#define ATOOLBARHUDELEMENT_H
#include "AUnitSelection.h"
#include "TObject.h"

class PGUIMenuBar;

using Toshi::TClass;
using Toshi::TObject;

class AToolbarHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AToolbarHudElement)

public:
    PGUIMenuBar* GetMenuBar();

protected:
    virtual void Imp_UpdateAesthetics(float deltaTime);

private:
    /* 0x04 */ unsigned char m_unk04[0x1C];
    /* 0x20 */ PGUIMenuBar* m_pMenuBar;

public:
    /* 0x24 */ unsigned char m_unk24[0x2C];
    /* 0x50 */ Toshi::TListener<AToolbarHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent> m_oUnitSelectionListener;
    Toshi::TListener<AToolbarHudElement, AUnitSelection, AUnitSelection::UnitSelectionEvent>& GetUnitSelectionListener();
};

#endif
