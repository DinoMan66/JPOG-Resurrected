// ACheatActivator (SimJP.exe): watches the input for cheat codes.
#ifndef ACHEATACTIVATOR_H
#define ACHEATACTIVATOR_H
#include "TObject.h"
#include "AStateClasses.h"

using Toshi::TClass;
using Toshi::TObject;

class ACheatActivator : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ACheatActivator)

public:
    enum Cheats
    {
    };

    void ResetCheatCodeInput();
    bool IsCheatActive(ACheatActivator::Cheats cheat);

private:
    /* 0x04 */ bool m_abCheatActive[0x2C];
    /* 0x30 */ int m_iCodeStep;
    /* 0x34 */ int m_iCodeLength;
    /* 0x38 */ Cheats m_ePendingCheat;

public:
    void ResetActiveCheats();
    void ActivateCheat(Cheats cheat);

private:
    static bool __stdcall OnCheatPopupResponse(ACheatActivator* activator, AMessagePopupState* popup,
                                               AMessagePopupState::ResponseEvent* event);
};

#endif
