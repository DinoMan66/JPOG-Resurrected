// AMenuState (SimJP.exe): a game state that shows a menu.
#ifndef AMENUSTATE_H
#define AMENUSTATE_H
#include "ARootState.h"
#include "TObject.h"

class AGUIMenu;
class AGUIMenuItem;
class ARootState;

using Toshi::TClass;
using Toshi::TObject;

class AMenuState : public ARootState
{
    TOSHI_DECLARE_CLASS(AMenuState)

public:
    enum MenuPosition
    {
        MENUPOSITION_2 = 2
    };

    virtual bool ParentAllowed(ARootState& parent);

protected:
    virtual bool DoMenuPreCommand(AGUIMenuItem* menuItem);

private:
    /* 0x1C */ unsigned char m_unk1C[0x2C];
    /* 0x48 */ AGUIMenu* m_pMenu;
    /* 0x4C */ AGUIMenuItem* m_pMenuItem;

protected:
    void SetMenu(AGUIMenu* menu, AGUIMenuItem* item);

public:
    virtual void OnDeactivate();

public:
    virtual void OnRemoval();
};

#endif
