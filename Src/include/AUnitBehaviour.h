// AUnitBehaviour (SimJP.exe): the behaviour a unit is running.
#ifndef AUNITBEHAVIOUR_H
#define AUNITBEHAVIOUR_H
#include "TObject.h"
#include "ADinoBehaviourLOD.h"
#include "AFSM.h"
#include "AParams.h"

class AActiveUnit;

using Toshi::TClass;
using Toshi::TObject;

class AUnitBehaviour : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitBehaviour)

public:
    virtual ~AUnitBehaviour();
    AUnitBehaviour();

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) unsigned int GetPrevBehaviour() const
    {
        return m_uiPrevBehaviour;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AParams& GetPassedParams()
    {
        return m_oPassedParams;
    }
    bool IsCallStackEmpty();
    void ClearLookFSM();
    bool SetLookFSM(const Toshi::TCString& name);

    void Create(AActiveUnit* unit);
    void ResetBehaviours();
    void Update();
    // Winds the running behaviour up first; gives back true when the new one has started
    bool SetBehaviour(unsigned int behaviour);
    void ForceBehaviour(unsigned int behaviour);
    void RunMachine(const AFSM* fsm);
    const AFSM* GetRunningMachine();
    // A machine calls another one and goes on in 'returnState' when that ends
    void PushCall(AFSM* fsm, AFSMState* returnState);
    AFSMState* PopCall();

private:
    // Runs a machine's exit states; gives back true at their end
    bool SetBehaviourInternal(AFSM* fsm);
    void SetCurrentState(AFSMState* state, unsigned int behaviour);

    struct Call : public Toshi::TNodeList<Call>::TNode
    {
        ~Call() {}

        /* 0x0C */ AFSM* m_pFSM;
        /* 0x10 */ AFSMState* m_pReturnState;
    };

    enum
    {
        FLAG_EXITING = 1,       // name: guess (SetBehaviourInternal)
        MAX_CALLS = 16
    };

    /* 0x04 */ AActiveUnit* m_pUnit;
    /* 0x08 */ unsigned int m_uiBehaviour;
    /* 0x0C */ unsigned int m_uiPrevBehaviour;
    /* 0x10 */ const AFSM* m_pFSM;
    /* 0x14 */ AFSMState* m_pState;
    /* 0x18 */ AUnitFSM* m_pUnitFSM;
    /* 0x1C */ unsigned short m_usFlags;
    /* 0x1E */ unsigned char m_unk1E[2];
    /* 0x20 */ ADinoBehaviourLOD m_oLOD;        // type: constructor
    /* 0x2C */ AParams m_oPassedParams;
    /* 0x38 */ Call m_aCalls[MAX_CALLS];
    /* 0x178 */ Toshi::TNodeList<Call> m_oCallStack;
    /* 0x188 */ Toshi::TNodeList<Call> m_oFreeCalls;
    /* 0x198 */ AFSMState* m_pLookState;
};

#endif
