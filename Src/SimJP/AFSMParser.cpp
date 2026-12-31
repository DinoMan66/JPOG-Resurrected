// AFSMParser: reads a behaviour file into a state machine.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AFSMParser.h"
#include "AFunctionMap.h"
#include "AUnitBehaviourMgr.h"
#include "TNewDelete.h"
#include "TVector.h"

// The words of a behaviour file. The names of these variables are not recorded; the texts are the original's.
static const Toshi::TCString s_sVars("vars");
static const Toshi::TCString s_sInt("int");
static const Toshi::TCString s_sFloat("float");
static const Toshi::TCString s_sBool("bool");
static const Toshi::TCString s_sString("string");
static const Toshi::TCString s_sVector2("vector2");
static const Toshi::TCString s_sVector3("vector3");
static const Toshi::TCString s_sState("state");
static const Toshi::TCString s_sMachine("machine");
static const Toshi::TCString s_sTransition("transition");
static const Toshi::TCString s_sAction("action");
static const Toshi::TCString s_sDefault("default");
static const Toshi::TCString s_sExitStart("exitstart");
static const Toshi::TCString s_sExitEnd("exitend");
static const Toshi::TCString s_sTrue("true");
static const Toshi::TCString s_sFalse("false");
static const Toshi::TCString s_sOpenBrace("{");
static const Toshi::TCString s_sCloseBrace("}");
static const Toshi::TCString s_sOpenBracket("(");
static const Toshi::TCString s_sCloseBracket(")");
static const Toshi::TCString s_sComma(",");
static const Toshi::TCString s_sGoto("goto");
static const Toshi::TCString s_sCall("call");
static const Toshi::TCString s_sDirect("direct");
static const Toshi::TCString s_sEqual("==");
static const Toshi::TCString s_sNotEqual("!=");
static const Toshi::TCString s_sLess("<");
static const Toshi::TCString s_sLessEqual("<=");
static const Toshi::TCString s_sGreater(">");
static const Toshi::TCString s_sGreaterEqual(">=");
static const Toshi::TCString s_sFSM("fsm::");

bool AFSMParser::LoadFSMFile(AUnitBehaviourMgr* manager, const Toshi::TCString& fileName, AFSM* fsm, bool addEndLink)
{
    bool result = false;
    m_pManager = manager;
    m_pFSM = fsm;
    m_oStates.DeleteAll();
    m_oTransitions.DeleteAll();
    m_oArguments.DeleteAll();
    if (OpenFile(fileName) == true)
    {
        result = ParseMachine();
        if (result == true)
        {
            result = ResolveTransitions();
        }
        if (result == true)
        {
            if (addEndLink == true)
            {
                result = AddEndLink();
            }
        }
        CloseFile();
    }
    m_oStates.DeleteAll();
    m_oTransitions.DeleteAll();
    m_oArguments.DeleteAll();
    return result;
}

bool AFSMParser::ParseMachine()
{
    if (GetToken(s_sMachine, false) == true)
    {
        if (!PeekToken(s_sOpenBrace) && !GetTokenVarName())
        {
            return false;
        }
        if (!GetToken(s_sOpenBrace, false))
        {
            return false;
        }
        while (!PeekToken(s_sCloseBrace))
        {
            if (!ParseState())
            {
                return false;
            }
        }
        GetToken(s_sCloseBrace, false);
    }
    if (m_pFSM->m_oStates.Count() == 0)
    {
        return false;
    }
    // both exit states or none
    if (m_pFSM->m_pExitEnd && !m_pFSM->m_pExitStart)
    {
        return false;
    }
    if (m_pFSM->m_pExitStart && !m_pFSM->m_pExitEnd)
    {
        return false;
    }
    return true;
}

// default|exitstart|exitend state name { actions and transitions }. The default state becomes the first one.
bool AFSMParser::ParseState()
{
    StateEntry* entry = new StateEntry;
    m_pState = new AFSMState;
    entry->m_pState = m_pState;
    m_oStates.InsertTail(entry);
    if (PeekToken(s_sDefault) == true)
    {
        GetToken(s_sDefault, false);
        m_pFSM->m_oStates.InsertHead(m_pState);
    }
    else
    {
        if (PeekToken(s_sExitStart) == true)
        {
            GetToken(s_sExitStart, false);
            m_pFSM->m_pExitStart = m_pState;
        }
        else if (PeekToken(s_sExitEnd) == true)
        {
            GetToken(s_sExitEnd, false);
            m_pFSM->m_pExitEnd = m_pState;
        }
        m_pFSM->m_oStates.InsertTail(m_pState);
    }
    if (GetToken(s_sState, false) != true)
    {
        return false;
    }
    if (!PeekToken(s_sOpenBrace))
    {
        if (!GetTokenVarName())
        {
            return false;
        }
        entry->m_sName = m_szToken;
    }
    if (!GetToken(s_sOpenBrace, false))
    {
        return false;
    }
    while (!PeekToken(s_sCloseBrace))
    {
        if (PeekToken(s_sAction) == true)
        {
            GetToken(s_sAction, false);
            if (!ParseAction(0))
            {
                return false;
            }
        }
        else if (PeekToken(s_sTransition) == true)
        {
            GetToken(s_sTransition, false);
            if (!ParseTransition())
            {
                return false;
            }
        }
        else
        {
            return false;
        }
    }
    GetToken(s_sCloseBrace, false);
    return true;
}

// name(argument, argument, ...). Without an action it makes one for the current state.
bool AFSMParser::ParseAction(AFSMAction* action)
{
    m_oArguments.DeleteAll();
    if (!action)
    {
        action = new AFSMAction;
        m_pState->m_oActions.InsertTail(action);
    }
    if (!GetTokenVarName())
    {
        return false;
    }
    action->m_pFunction = m_pManager->GetFunctionMap(m_szToken);
    if (!action->m_pFunction)
    {
        return false;
    }
    int (__stdcall *convert)(const char*) = action->m_pFunction->m_pConvert;
    if (!GetToken(s_sOpenBracket, false))
    {
        return false;
    }
    if (!PeekToken(s_sCloseBracket))
    {
        ArgumentEntry* argument = new ArgumentEntry;
        m_oArguments.InsertTail(argument);
        if (!ParseArgument(argument->m_oValue, convert))
        {
            return false;
        }
        while (PeekToken(s_sComma) == true)
        {
            GetToken(s_sComma, false);
            argument = new ArgumentEntry;
            m_oArguments.InsertTail(argument);
            if (!ParseArgument(argument->m_oValue, convert))
            {
                return false;
            }
        }
    }
    if (!GetToken(s_sCloseBracket, false))
    {
        return false;
    }
    action->m_oParams.SetNumParams(m_oArguments.Count());
    Toshi::TNodeList<ArgumentEntry>::Iterator it = m_oArguments.Begin();
    for (int index = 0; it != m_oArguments.End(); index++)
    {
        action->m_oParams.SetParam(index, it->m_oValue);
        ++it;
    }
    return true;
}

// transition function(...) <comparison> value { actions direct call machine goto state }
bool AFSMParser::ParseTransition()
{
    AFSMTransition* transition = new AFSMTransition;
    m_pState->m_oActions.InsertTail(transition);
    transition->m_pFunction = 0;
    transition->m_pTarget = 0;
    transition->m_pCompare = 0;
    if (!PeekToken(s_sOpenBrace))
    {
        if (!ParseAction(transition))
        {
            return false;
        }
        if (!PeekToken(s_sOpenBrace))
        {
            if (PeekToken(s_sEqual) == true)
            {
                transition->m_pCompare = &AParam::operator==;
                GetToken(s_sEqual, false);
            }
            else if (PeekToken(s_sNotEqual) == true)
            {
                transition->m_pCompare = &AParam::operator!=;
                GetToken(s_sNotEqual, false);
            }
            else if (PeekToken(s_sLessEqual) == true)
            {
                transition->m_pCompare = &AParam::operator<=;
                GetToken(s_sLessEqual, false);
            }
            else if (PeekToken(s_sLess) == true)
            {
                transition->m_pCompare = &AParam::operator<;
                GetToken(s_sLess, false);
            }
            else if (PeekToken(s_sGreaterEqual) == true)
            {
                transition->m_pCompare = &AParam::operator>=;
                GetToken(s_sGreaterEqual, false);
            }
            else if (PeekToken(s_sGreater) == true)
            {
                transition->m_pCompare = &AParam::operator>;
                GetToken(s_sGreater, false);
            }
            else
            {
                return false;
            }
            if (!ParseArgument(transition->m_oValue, 0))
            {
                return false;
            }
        }
        else
        {
            // no comparison: the result has to be true
            transition->m_pCompare = &AParam::operator==;
            transition->m_oValue = true;
        }
    }
    if (!GetToken(s_sOpenBrace, false))
    {
        return false;
    }
    while (PeekToken(s_sAction) == true)
    {
        GetToken(s_sAction, false);
        AFSMAction* action = new AFSMAction;
        if (!ParseAction(action))
        {
            delete action;
            return false;
        }
        transition->m_oActions.InsertTail(action);
    }
    if (PeekToken(s_sDirect) == true)
    {
        GetToken(s_sDirect, false);
        transition->m_uiFlags |= AFSMTransition::FLAG_DIRECT;
    }
    if (PeekToken(s_sCall) == true)
    {
        GetToken(s_sCall, false);
        if (!GetTokenVarName())
        {
            return false;
        }
        transition->m_pCallFSM = m_pManager->GetFSM(m_szToken);
        transition->m_uiFlags |= AFSMTransition::FLAG_CALL;
        if (!transition->m_pCallFSM)
        {
            return false;
        }
    }
    else if (!GetToken(s_sGoto, false))
    {
        return false;
    }
    if (!GetTokenVarName())
    {
        return false;
    }
    TransitionEntry* entry = new TransitionEntry;
    entry->m_pTransition = transition;
    entry->m_sTarget = m_szToken;
    if (!GetToken(s_sCloseBrace, false))
    {
        return false;
    }
    m_oTransitions.InsertTail(entry);
    return true;
}

bool AFSMParser::ParseArgument(AParam& value, int (__stdcall *convert)(const char* name))
{
    if (PeekToken(s_sTrue) == true)
    {
        GetToken(s_sTrue, false);
        value = true;
    }
    else if (PeekToken(s_sFalse) == true)
    {
        GetToken(s_sFalse, false);
        value = false;
    }
    else if (PeekToken(s_sFSM) == true)
    {
        // a machine that is already loaded, or the one being read
        GetToken(s_sFSM, false);
        if (!GetTokenString())
        {
            return false;
        }
        AFSM* fsm = m_pManager->GetFSM(m_szToken);
        if (!fsm && m_pFSM->m_sName.CompareNoCase(m_szToken, -1) == 0)
        {
            fsm = m_pFSM;
        }
        if (!fsm)
        {
            return false;
        }
        value = static_cast<const void*>(fsm);
    }
    else if (GetTokenString() == true)
    {
        if (convert)
        {
            value = convert(m_szToken);
        }
        else
        {
            value = m_szToken;
        }
    }
    else
    {
        bool isFloat;
        int number;
        float floatNumber;
        if (GetTokenNumber(isFloat, number, floatNumber) == true)
        {
            if (isFloat)
            {
                value = floatNumber;
            }
            else
            {
                value = number;
            }
        }
        else
        {
            return false;
        }
    }
    return true;
}

// { type name type name ... }; nothing calls this
bool AFSMParser::ParseVars()
{
    if (!GetToken(s_sOpenBrace, false))
    {
        return false;
    }
    while (!PeekToken(s_sCloseBrace))
    {
        AFSM::Var* var = new AFSM::Var;
        if (PeekToken(s_sInt) == true)
        {
            GetToken(s_sInt, false);
            var->m_oValue = 0;
        }
        else if (PeekToken(s_sFloat) == true)
        {
            GetToken(s_sFloat, false);
            var->m_oValue = 0.0f;
        }
        else if (PeekToken(s_sString) == true)
        {
            GetToken(s_sString, false);
            var->m_oValue = " ";
        }
        else if (PeekToken(s_sBool) == true)
        {
            GetToken(s_sBool, false);
            var->m_oValue = false;
        }
        else if (PeekToken(s_sVector2) == true)
        {
            GetToken(s_sVector2, false);
            var->m_oValue = Toshi::TVector2::VEC_ZERO;
        }
        else if (PeekToken(s_sVector3) == true)
        {
            GetToken(s_sVector3, false);
            var->m_oValue = Toshi::TVector3::VEC_ZERO;
        }
        if (!GetTokenVarName())
        {
            return false;
        }
        var->m_sName = m_szToken;
        m_pFSM->m_oVars.InsertTail(var);
    }
    GetToken(s_sCloseBrace, false);
    return true;
}

bool AFSMParser::ResolveTransitions()
{
    for (Toshi::TNodeList<TransitionEntry>::Iterator it = m_oTransitions.Begin(); it != m_oTransitions.End(); ++it)
    {
        it->m_pTransition->m_pTarget = 0;
        for (Toshi::TNodeList<StateEntry>::Iterator state = m_oStates.Begin(); state != m_oStates.End(); ++state)
        {
            if (state->m_sName.CompareNoCase(it->m_sTarget, -1) == 0)
            {
                it->m_pTransition->m_pTarget = state->m_pState;
                break;
            }
        }
        if (!it->m_pTransition->m_pTarget)
        {
            return false;
        }
    }
    return true;
}

// Gives the last exit state a transition that returns to the calling machine
bool AFSMParser::AddEndLink()
{
    if (m_pFSM->m_pExitEnd && m_pFSM->m_pExitStart)
    {
        AFSMTransition* transition = new AFSMTransition;
        transition->m_pFunction = 0;
        transition->m_pTarget = m_pFSM->m_pExitEnd;
        transition->m_pCompare = 0;
        transition->m_oValue = true;
        transition->m_uiFlags |= AFSMTransition::FLAG_DIRECT | AFSMTransition::FLAG_RETURN;
        m_pFSM->m_pExitEnd->m_oActions.InsertTail(transition);
        return true;
    }
    return false;
}
