// ACheatActivator (SimJP.exe): watches the input for cheat codes.
#ifndef ACHEATACTIVATOR_H
#define ACHEATACTIVATOR_H
#include "TObject.h"
#include "AStateClasses.h"

using Toshi::TClass;
using Toshi::TObject;

class AGUIMenuItem;
class AInputMap;

class ACheatActivator : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ACheatActivator)

public:
    ACheatActivator();

public:
    enum Cheats
    {
    };

    void ResetCheatCodeInput();
    bool ProcessCheatCodeInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap);
    bool ProcessCheatCodeInput(AGUICommands::eSimJPCommandEnum command);
    bool IsCheatActive(ACheatActivator::Cheats cheat);

private:
    // One cheat: its name, the commands that switch it on and the text of the question.
    struct CheatCodeRef
    {
        /* 0x00 */ const char* m_pName;
        /* 0x04 */ AGUICommands::eSimJPCommandEnum m_aeCommands[8];
        /* 0x24 */ int m_iNumCommands;
        /* 0x28 */ int m_iTextID;
    };
    enum
    {
        NUM_CHEATS = 33,
        MAX_COMMANDS = 8
    };

    // The last commands, a ring buffer. name: guess (the original frees it after the listener, so it is a member of its own)
    struct CommandBuffer
    {
        CommandBuffer(int maxCommands)
            : m_iCodeStep(0), m_iCodeLength(0)
        {
            m_iMaxCommands = maxCommands;
            m_peCommands = new AGUICommands::eSimJPCommandEnum[maxCommands];
        }
        ~CommandBuffer()
        {
            delete[] m_peCommands;
        }

        /* 0x00 */ AGUICommands::eSimJPCommandEnum* m_peCommands;
        /* 0x04 */ int m_iMaxCommands;
        /* 0x08 */ int m_iCodeStep;
        /* 0x0C */ int m_iCodeLength;
    };

    static const CheatCodeRef m_aAllCheats[];

    /* 0x04 */ bool m_abCheatActive[0x24];
    /* 0x28 */ CommandBuffer m_oCommands;
    /* 0x38 */ Cheats m_ePendingCheat;

public:
    void ResetActiveCheats();
    void ActivateCheat(Cheats cheat);
    virtual ~ACheatActivator();
    void TriggerCheatPopup(Cheats cheat);
    bool DoMenuCommand(const Toshi::TLString& label);
    static void __stdcall FillCheatMenu(AGUIMenuItem* menu);

private:
    bool IsMatchCheatCode(const AGUICommands::eSimJPCommandEnum* const commands, int numCommands);
    static bool __stdcall OnCheatPopupResponse(ACheatActivator* activator, AMessagePopupState* popup,
                                               AMessagePopupState::ResponseEvent* event);

private:
    /* 0x3C */ Toshi::TListener<ACheatActivator, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oPopupListener;
};

#endif
