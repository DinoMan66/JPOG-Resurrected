// AUnitOrders (SimJP.exe): the order and command menus of a unit.
#ifndef AUNITORDERS_H
#define AUNITORDERS_H
#include "TObject.h"

class AGUIMenuItem;

using Toshi::TClass;
using Toshi::TObject;

class AUnitOrders : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitOrders)

public:
    AGUIMenuItem* GetOrderMenu();
    AGUIMenuItem* GetCommandMenu();

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ AGUIMenuItem* m_pCommandMenu;
    /* 0x14 */ AGUIMenuItem* m_pOrderMenu;
};

#endif
