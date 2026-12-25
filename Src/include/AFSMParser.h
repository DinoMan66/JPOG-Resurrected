// AFSMParser (SimJP.exe): reads a behaviour file into a state machine.
#ifndef AFSMPARSER_H
#define AFSMPARSER_H
#include "AFSM.h"
#include "AParser.h"

class AUnitBehaviourMgr;

class AFSMParser : public AParser
{
    TOSHI_DECLARE_CLASS(AFSMParser)

public:
    AFSMParser();
    virtual ~AFSMParser();
    // addEndLink: the machine is called by others and returns at its end
    bool LoadFSMFile(AUnitBehaviourMgr* manager, const Toshi::TCString& fileName, AFSM* fsm, bool addEndLink);

protected:
    bool ParseMachine();
    bool ParseState();
    bool ParseAction(AFSMAction* action);
    bool ParseTransition();
    bool ParseArgument(AParam& value, int (__stdcall *convert)(const char* name));
    bool ParseVars();
    bool ResolveTransitions();
    bool AddEndLink();

private:
    struct StateEntry : public Toshi::TNodeList<StateEntry>::TNode
    {
        /* 0x0C */ Toshi::TCString m_sName;
        /* 0x14 */ AFSMState* m_pState;
    };

    // A transition whose target state is only known by name until the whole file is read
    struct TransitionEntry : public Toshi::TNodeList<TransitionEntry>::TNode
    {
        /* 0x0C */ Toshi::TCString m_sTarget;
        /* 0x14 */ AFSMTransition* m_pTransition;
    };

    struct ArgumentEntry : public Toshi::TNodeList<ArgumentEntry>::TNode
    {
        /* 0x0C */ AParam m_oValue;
    };

    /* 0x2114 */ AFSM* m_pFSM;
    /* 0x2118 */ AFSMState* m_pState;       // the state being read
    /* 0x211C */ AUnitBehaviourMgr* m_pManager;
    /* 0x2120 */ Toshi::TNodeList<StateEntry> m_oStates;
    /* 0x2130 */ Toshi::TNodeList<TransitionEntry> m_oTransitions;
    /* 0x2140 */ Toshi::TNodeList<ArgumentEntry> m_oArguments;
};

#endif
