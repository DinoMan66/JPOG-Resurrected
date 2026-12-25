// AUnitOrdersState (SimJP.exe): the state that gives orders to a unit.
#ifndef AUNITORDERSSTATE_H
#define AUNITORDERSSTATE_H
#include "AMenuState.h"
#include "TObject.h"
#include "TManagedPtr.h"
#include "AUnit.h"
#include "AUnitOrder.h"

class AGUIMenuItem;

using Toshi::TClass;
using Toshi::TObject;

class AUnitOrdersState : public AMenuState
{
    TOSHI_DECLARE_CLASS(AUnitOrdersState)

public:
    AUnitOrdersState(Toshi::TManagedPtr<AUnitProxy> unit, AUnitOrder::Type type);
    virtual ~AUnitOrdersState();

private:
    static bool __stdcall update_menu_item(PGUIMenuTreeItem* item, void* state);

    /* 0x94 */ Toshi::TManagedPtr<AUnitProxy> m_pUnit;

protected:
    void UpdateMenu();

protected:
    virtual void DoMenuCommand(AGUIMenuItem* item);
    virtual void DoMenuChange(AGUIMenuItem* item);
    virtual bool DoMenuPreCommand(AGUIMenuItem* item);

public:
    virtual void OnRemoval();

protected:
    virtual MenuPosition GetMenuPosition();
public:
    virtual bool OnUpdate(float);

public:
    virtual void OnInsertion();

public:
    virtual void OnActivate();

public:
    virtual void OnDeactivate();

public:
    virtual void FlushUnitProxy();
};

#endif
