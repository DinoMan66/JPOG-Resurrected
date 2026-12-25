// AMissionParser (SimJP.exe): reads a mission file (Data/Missions/*.mis) into a mission state machine.
#ifndef AMISSIONPARSER_H
#define AMISSIONPARSER_H
#include "AGameController.h"
#include "AMission.h"
#include "AMissionFSM.h"
#include "AParser.h"

class AMissionController;

class AMissionParser : public AParser
{
    TOSHI_DECLARE_CLASS(AMissionParser)

public:
    AMissionParser();
    virtual ~AMissionParser();
    bool LoadMissionFile(AMissionController* controller, const Toshi::TCString& fileName, AMissionFSM* fsm);

protected:
    // What ParseArgument found, when it was not a constant
    enum
    {
        ARGUMENT_VARIABLE = 1,
        ARGUMENT_FUNCTION = 2
    };

    bool ParseMission();
    bool ParseState();
    bool ParseAction(AMissionFSMAction* action, const char* name);
    bool ParseTransition();
    bool ParseAssignment(AMissionFSMAction** result);
    bool ParseArgument(AParam& value, unsigned int& flags, bool allowFunction);
    bool ParseSpawn();
    bool ParseInfo();
    bool ParseSystemActive();
    bool ParseFeatureEnable();
    bool ParseFeatureDisable();
    bool ParseResearchDisable();
    bool ParseMailDisable();
    bool ParseFossilsEnable();
    bool ParseObjParam();
    bool ParseMisParam();
    bool ParseVars();
    bool ParseHint();
    bool ParseHintObj();
    bool ResolveTransitions();
    bool ResolveSaveStates();
    int GetVarIndex(const char* name);

private:
    // A state of the file, with the name of the state a saved game resumes in
    struct StateEntry : public Toshi::TNodeList<StateEntry>::TNode
    {
        /* 0x0C */ Toshi::TPCString m_sName;
        /* 0x10 */ Toshi::TPCString m_sSaveState;
        /* 0x14 */ AMissionFSMState* m_pState;
    };

    // A transition whose target state is only known by name until the whole file is read
    struct TransitionEntry : public Toshi::TNodeList<TransitionEntry>::TNode
    {
        /* 0x0C */ Toshi::TPCString m_sTarget;
        /* 0x10 */ AMissionFSMTransition* m_pTransition;
    };

    struct ArgumentEntry : public Toshi::TNodeList<ArgumentEntry>::TNode
    {
        /* 0x0C */ AParam m_oValue;
    };

    struct VarEntry : public Toshi::TNodeList<VarEntry>::TNode
    {
        /* 0x0C */ Toshi::TPCString m_sName;
    };

    AMission::eMissionInfo StringToMissionInfo(const char* name) const;
    const Toshi::TCString& MissionInfoToString(AMission::eMissionInfo info) const;
    const Toshi::TCString& GameSystemToString(AGameController::GAMESYSTEMS system) const;
    AGameController::GAMESYSTEMS StringToGameSystem(const char* name) const;

    /* 0x2114 */ AMissionFSM* m_pFSM;
    /* 0x2118 */ AMissionFSMState* m_pState;        // the state being read
    /* 0x211C */ AMissionController* m_pController;
    /* 0x2120 */ Toshi::TNodeList<StateEntry> m_oStates;
    /* 0x2130 */ Toshi::TNodeList<TransitionEntry> m_oTransitions;
    /* 0x2140 */ Toshi::TNodeList<ArgumentEntry> m_oArguments;
    /* 0x2150 */ Toshi::TNodeList<VarEntry> m_oVars;
};

#endif
