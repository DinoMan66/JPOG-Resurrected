// The behaviour state machines of the units (SimJP.exe). A behaviour file is parsed into an AFSM: a list of states,
// each with a list of actions. The same design as the mission state machine (AMissionFSM.h).
#ifndef AFSM_H
#define AFSM_H
#include "AParam.h"
#include "AParams.h"
#include "TCString.h"
#include "TNodeList.h"

// A variable of a behaviour file.
struct __declspec(dllexport) AFSMVar : public Toshi::TNodeList<AFSMVar>::TNode
{
    AFSMVar() {}

    /* 0x0C */ Toshi::TCString m_oName;
    /* 0x14 */ AParam m_oValue;
};

class AActiveUnit;
class AUnitBehaviour;
struct AFSM;
struct AFSMState;
struct AFunctionMap;

// Calls one behaviour function of the unit
struct __declspec(dllexport) AFSMAction : public Toshi::TNodeList<AFSMAction>::TNode
{
    AFSMAction()
    {
        m_uiFlags = 0;
    }
    virtual ~AFSMAction()
    {
    }
    // Gives back the state to go to, or null to stay in the current one
    virtual AFSMState* ExecuteAction(AActiveUnit* unit);

    /* 0x10 */ AFunctionMap* m_pFunction;
    /* 0x14 */ AParams m_oParams;
    /* 0x20 */ unsigned char m_uiFlags;     // AFSMTransition's flags
};

struct __declspec(dllexport) AFSMTransition : public AFSMAction
{
    enum
    {
        FLAG_DIRECT = 1,    // name: string ("direct"); the next state is updated in the same step
        FLAG_CALL = 2,      // name: string ("call"); runs another machine first
        FLAG_RETURN = 4     // name: guess, set by AFSMParser::AddEndLink; ends a called machine
    };

    AFSMTransition()
    {
    }
    virtual ~AFSMTransition()
    {
    }
    virtual AFSMState* ExecuteAction(AActiveUnit* unit);
    virtual void ExecuteActionList(AActiveUnit* unit);

    // The function's result is compared with the value
    /* 0x24 */ AParam m_oValue;
    /* 0x2C */ bool (AParam::*m_pCompare)(const AParam&);
    /* 0x30 */ AFSMState* m_pTarget;
    /* 0x34 */ AFSM* m_pCallFSM;
    /* 0x38 */ Toshi::TNodeList<AFSMAction> m_oActions;     // run when the transition is taken
};

struct __declspec(dllexport) AFSMState : public Toshi::TNodeList<AFSMState>::TNode
{
    // Runs the actions until a transition is taken; gives back the state the unit is in afterwards
    AFSMState* Update(AActiveUnit* unit, AUnitBehaviour* behaviour);

    /* 0x0C */ Toshi::TNodeList<AFSMAction> m_oActions;
};

struct __declspec(dllexport) AFSM : public Toshi::TNodeList<AFSM>::TNode
{
    struct Var : public Toshi::TNodeList<Var>::TNode
    {
        /* 0x0C */ Toshi::TCString m_sName;
        /* 0x14 */ AParam m_oValue;
    };

    AFSM();
    ~AFSM()
    {
    }

    /* 0x0C */ Toshi::TCString m_sName;
    /* 0x14 */ Toshi::TNodeList<AFSMState> m_oStates;
    // The states that wind the behaviour up before another one starts
    /* 0x24 */ AFSMState* m_pExitStart;     // name: string ("exitstart")
    /* 0x28 */ AFSMState* m_pExitEnd;       // name: string ("exitend")
    /* 0x2C */ Toshi::TNodeList<Var> m_oVars;
};

// The machines of one unit type, by behaviour number
struct __declspec(dllexport) AUnitFSM : public Toshi::TNodeList<AUnitFSM>::TNode
{
    AUnitFSM();
    ~AUnitFSM()
    {
    }

    enum
    {
        NUM_BEHAVIOURS = 26
    };

    /* 0x0C */ Toshi::TCString m_sName;
    /* 0x14 */ AFSM* m_apFSMs[NUM_BEHAVIOURS];
};

#endif
