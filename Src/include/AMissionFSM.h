// The mission state machine (SimJP.exe). A mission file is parsed into an AMissionFSM: a list of states, each
// with a list of actions. A transition is an action that compares two values and names the state to go to.
#ifndef AMISSIONFSM_H
#define AMISSIONFSM_H
#include "AParam.h"
#include "AParams.h"
#include "TCString.h"
#include "TNodeList.h"
#include "TPString.h"

class AMission;
struct AMissionFnMap;
struct AMissionFSMState;

// Calls one script function of the mission
struct __declspec(dllexport) AMissionFSMAction : public Toshi::TNodeList<AMissionFSMAction>::TNode
{
    AMissionFSMAction()
    {
        m_uiFlags = 0;
    }
    virtual ~AMissionFSMAction()
    {
    }
    // Gives back the state to go to, or null to stay in the current one
    virtual AMissionFSMState* ExecuteAction(AMission* mission);

    /* 0x10 */ AMissionFnMap* m_pFunction;
    /* 0x14 */ AParams m_oParams;
    /* 0x20 */ unsigned char m_uiFlags;     // bit 0: a direct transition
};

struct __declspec(dllexport) AMissionFSMTransition : public AMissionFSMAction
{
    enum
    {
        FLAG_DIRECT = 1     // name: string ("direct"); the target state is updated in the same step
    };

    AMissionFSMTransition()
    {
    }
    virtual ~AMissionFSMTransition()
    {
    }
    virtual AMissionFSMState* ExecuteAction(AMission* mission);
    virtual void ExecuteActionList(AMission* mission);

    // The right side of the condition; the left side is the action's own function and parameters
    /* 0x24 */ AMissionFnMap* m_pRightFunction;
    /* 0x28 */ AParams m_oRightParams;
    /* 0x34 */ bool (AParam::*m_pCompare)(const AParam&);
    /* 0x38 */ AMissionFSMState* m_pTarget;
    /* 0x3C */ int m_unk3C;     // set by neither the constructor nor the parser
    /* 0x40 */ Toshi::TNodeList<AMissionFSMAction> m_oActions;      // run when the transition is taken
};

// variable = function(...)
struct __declspec(dllexport) AMissionFSMAssignFromFn : public AMissionFSMAction
{
    AMissionFSMAssignFromFn()
    {
    }
    virtual AMissionFSMState* ExecuteAction(AMission* mission);

    /* 0x24 */ int m_iVar;
};

// variable = variable
struct __declspec(dllexport) AMissionFSMAssignFromVar : public AMissionFSMAction
{
    AMissionFSMAssignFromVar()
    {
    }
    virtual AMissionFSMState* ExecuteAction(AMission* mission);

    /* 0x24 */ int m_iVar;
    /* 0x28 */ int m_iSourceVar;
};

// variable = constant
struct __declspec(dllexport) AMissionFSMAssignDirect : public AMissionFSMAction
{
    AMissionFSMAssignDirect()
    {
    }
    virtual ~AMissionFSMAssignDirect()
    {
    }
    virtual AMissionFSMState* ExecuteAction(AMission* mission);

    /* 0x24 */ int m_iVar;
    /* 0x28 */ AParam m_oValue;
};

struct __declspec(dllexport) AMissionFSMState : public Toshi::TNodeList<AMissionFSMState>::TNode
{
    AMissionFSMState();
    ~AMissionFSMState()
    {
    }
    // Runs the actions until a transition is taken; gives back the state the mission is in afterwards
    AMissionFSMState* Update(AMission* mission);

    /* 0x0C */ Toshi::TNodeList<AMissionFSMAction> m_oActions;
    /* 0x1C */ AMissionFSMState* m_pSaveState;      // the state a saved game resumes in
    /* 0x20 */ Toshi::TPCString m_sName;
};

struct __declspec(dllexport) AMissionFSM : public Toshi::TNodeList<AMissionFSM>::TNode
{
    AMissionFSM();
    ~AMissionFSM()
    {
    }

    /* 0x0C */ Toshi::TCString m_sName;
    /* 0x14 */ Toshi::TCString m_sFileName;
    /* 0x1C */ AMissionFSMState m_oSetupState;      // the actions of the file's dot commands, run once by AMission::Create
    /* 0x40 */ AMissionFSMState* m_pFinalState;     // name: string ("final")
    /* 0x44 */ Toshi::TNodeList<AMissionFSMState> m_oStates;
    /* 0x54 */ int m_iNumVars;
};

#endif
