// AMissionParser: reads a mission file into a mission state machine.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AMissionParser.h"
#include "AMissionController.h"
#include "AMissionFnMap.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TPString.h"
#include "TSystem.h"

// The words of a mission file, then the names of the functions its dot commands call, of the game's systems and
// of the entries of .info. The names of these variables are not recorded; the texts are the original's.
static const Toshi::TCString s_sInfo(".info");
static const Toshi::TCString s_sSystemActive(".systemactive");
static const Toshi::TCString s_sFeatureDisable(".featuredisable");
static const Toshi::TCString s_sFeatureEnable(".featureenable");
static const Toshi::TCString s_sResearchComplete(".researchcomplete");
static const Toshi::TCString s_sMailDisable(".maildisable");
static const Toshi::TCString s_sFossilsEnable(".fossilsenable");
static const Toshi::TCString s_sObjParam(".objparam");
static const Toshi::TCString s_sMisParam(".misparam");
static const Toshi::TCString s_sHint(".hint");
static const Toshi::TCString s_sObjHint(".objhint");
static const Toshi::TCString s_sTip("tip");
static const Toshi::TCString s_sObj("obj");
static const Toshi::TCString s_sDesc("desc");
static const Toshi::TCString s_sVar(".var");
static const Toshi::TCString s_sState("state");
static const Toshi::TCString s_sMission("mission");
static const Toshi::TCString s_sTransition("transition");
static const Toshi::TCString s_sAction("action");
static const Toshi::TCString s_sSaveState("savestate");
static const Toshi::TCString s_sGoto("goto");
static const Toshi::TCString s_sDirect("direct");
static const Toshi::TCString s_sSpawn("spawn");
static const Toshi::TCString s_sFinal("final");
static const Toshi::TCString s_sFSM("fsm::");
static const Toshi::TCString s_sTrue("true");
static const Toshi::TCString s_sFalse("false");
static const Toshi::TCString s_sOpenBrace("{");
static const Toshi::TCString s_sCloseBrace("}");
static const Toshi::TCString s_sOpenBracket("(");
static const Toshi::TCString s_sCloseBracket(")");
static const Toshi::TCString s_sComma(",");
static const Toshi::TCString s_sEqual("==");
static const Toshi::TCString s_sNotEqual("!=");
static const Toshi::TCString s_sLess("<");
static const Toshi::TCString s_sLessEqual("<=");
static const Toshi::TCString s_sGreater(">");
static const Toshi::TCString s_sGreaterEqual(">=");
static const Toshi::TCString s_sAssign("=");
static const Toshi::TCString s_sInfoFn("SysInternalInfoFn");
static const Toshi::TCString s_sSystemActiveFn("SysInternalSystemActiveFn");
static const Toshi::TCString s_sFeatureDisableFn("SysInternalFeatureDisableFn");
static const Toshi::TCString s_sFeatureEnableFn("SysInternalFeatureEnableFn");
static const Toshi::TCString s_sResearchDisableFn("SysInternalResearchDisableFn");
static const Toshi::TCString s_sMailDisableFn("SysInternalMailDisableFn");
static const Toshi::TCString s_sFossilsEnableFn("SysInternalFossilsEnableFn");
static const Toshi::TCString s_sObjParamFn("SysInternalObjParamFn");
static const Toshi::TCString s_sMisParamFn("SysInternalMisParamFn");
static const Toshi::TCString s_sSpawnMissionFn("SysInternalSpawnMissionFn");
static const Toshi::TCString s_sGetParamVarFn("SysInternalGetParamVarFn");
static const Toshi::TCString s_sGetParamOneFn("SysInternalGetParamOneFn");
static const Toshi::TCString s_sHintFn("SysInternalHintFn");
static const Toshi::TCString s_sHintObjFn("SysInternalHintObjFn");
static const Toshi::TCString s_sSystemDNA("DNA Acquisition");
static const Toshi::TCString s_sSystemVisitorPool("Visitor Pool");
static const Toshi::TCString s_sSystemEconomy("Economy");
static const Toshi::TCString s_sSystemCorporate("Corporate System");
static const Toshi::TCString s_sSystemBuildMenu("Build Menu");
static const Toshi::TCString s_sSystemEnclosureAnalyser("Enclosure Analyser");
static const Toshi::TCString s_sSystemDNA2("DNA Acquisition");
static const Toshi::TCString s_sSystemMail("Mail");
static const Toshi::TCString s_sSystemUnknown("Unknown");
static const Toshi::TCString s_sInfoTitle("title");
static const Toshi::TCString s_sInfoDifficulty("difficulty");
static const Toshi::TCString s_sInfoLocation("location");
static const Toshi::TCString s_sInfoBudget("budget");
static const Toshi::TCString s_sInfoSaveState("savestate");
static const Toshi::TCString s_sInfoObjectives("objectives");
static const Toshi::TCString s_sInfoGiveResearch("giveresearch");
static const Toshi::TCString s_sInfoUnknown("unknown");
static const Toshi::TCString s_sRanger("Ranger");
static const Toshi::TCString s_sSafari("Safari");

bool AMissionParser::LoadMissionFile(AMissionController* controller, const Toshi::TCString& fileName, AMissionFSM* fsm)
{
    bool result = false;
    m_pController = controller;
    m_pFSM = fsm;
    m_pState = 0;
    m_oStates.DeleteAll();
    m_oTransitions.DeleteAll();
    m_oArguments.DeleteAll();
    m_oVars.DeleteAll();
    m_pFSM->m_sFileName = fileName;
    if (OpenFile(fileName) == true)
    {
        result = ParseMission();
        if (result == true)
        {
            result = ResolveTransitions();
        }
        if (result == true)
        {
            result = ResolveSaveStates();
        }
        CloseFile();
    }
    m_oStates.DeleteAll();
    m_oTransitions.DeleteAll();
    m_oArguments.DeleteAll();
    m_oVars.DeleteAll();
    return result;
}

bool AMissionParser::ParseMission()
{
    if (GetToken(s_sMission, false) == true)
    {
        if (!PeekToken(s_sOpenBrace))
        {
            if (!GetTokenVarName())
            {
                return false;
            }
            m_pFSM->m_sName = m_szToken;
        }
        if (!GetToken(s_sOpenBrace, false))
        {
            return false;
        }
        if (PeekToken(s_sInfo) == true)
        {
            if (!ParseInfo())
            {
                return false;
            }
        }
        if (PeekToken(s_sSystemActive) == true)
        {
            if (!ParseSystemActive())
            {
                return false;
            }
        }
        if (PeekToken(s_sFeatureDisable) == true)
        {
            if (!ParseFeatureDisable())
            {
                return false;
            }
        }
        if (PeekToken(s_sFeatureEnable) == true)
        {
            if (!ParseFeatureEnable())
            {
                return false;
            }
        }
        if (PeekToken(s_sResearchComplete) == true)
        {
            if (!ParseResearchDisable())
            {
                return false;
            }
        }
        if (PeekToken(s_sMailDisable) == true)
        {
            if (!ParseMailDisable())
            {
                return false;
            }
        }
        if (PeekToken(s_sFossilsEnable) == true)
        {
            if (!ParseFossilsEnable())
            {
                return false;
            }
        }
        if (PeekToken(s_sMisParam) == true)
        {
            if (!ParseMisParam())
            {
                return false;
            }
        }
        if (PeekToken(s_sObjParam) == true)
        {
            if (!ParseObjParam())
            {
                return false;
            }
        }
        if (PeekToken(s_sVar) == true)
        {
            if (!ParseVars())
            {
                return false;
            }
        }
        while (true)
        {
            if (PeekToken(s_sObjHint) == true)
            {
                if (!ParseHintObj())
                {
                    return false;
                }
            }
            else if (PeekToken(s_sHint) == true)
            {
                if (!ParseHint())
                {
                    return false;
                }
            }
            else
            {
                break;
            }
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
    return true;
}

bool AMissionParser::ParseState()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    StateEntry* entry = new StateEntry;
    bool hasSaveState = false;
    m_pState = new AMissionFSMState;
    entry->m_pState = m_pState;
    m_oStates.InsertTail(entry);
    if (PeekToken(s_sFinal) == true)
    {
        GetToken(s_sFinal, false);
        m_pFSM->m_pFinalState = m_pState;
    }
    m_pFSM->m_oStates.InsertTail(m_pState);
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
        entry->m_sName = pool->Get(m_szToken);
        m_pState->m_sName = pool->Get(m_szToken);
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
            if (!ParseAction(0, 0))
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
        else if (PeekToken(s_sSpawn) == true)
        {
            GetToken(s_sSpawn, false);
            if (!ParseSpawn())
            {
                return false;
            }
        }
        else if (PeekToken(s_sSaveState) == true)
        {
            if (hasSaveState == true)
            {
                return false;
            }
            GetToken(s_sSaveState, false);
            if (!GetTokenVarName())
            {
                return false;
            }
            entry->m_sSaveState = pool->Get(m_szToken);
            hasSaveState = true;
        }
        else
        {
            if (GetTokenVarName() != true)
            {
                return false;
            }
            if (!ParseAssignment(0))
            {
                return false;
            }
        }
    }
    GetToken(s_sCloseBrace, false);
    if (!hasSaveState)
    {
        entry->m_sSaveState = entry->m_sName;
    }
    return true;
}

// name(argument, argument, ...). Without an action it makes one for the current state; without a name it reads one.
bool AMissionParser::ParseAction(AMissionFSMAction* action, const char* name)
{
    unsigned int flags = 0;
    m_oArguments.DeleteAll();
    if (!action)
    {
        action = new AMissionFSMAction;
        m_pState->m_oActions.InsertTail(action);
    }
    if (!name)
    {
        if (!GetTokenVarName())
        {
            return false;
        }
        name = m_szToken;
    }
    action->m_pFunction = m_pController->GetFunctionMap(name);
    if (!action->m_pFunction)
    {
        return false;
    }
    if (!GetToken(s_sOpenBracket, false))
    {
        return false;
    }
    if (!PeekToken(s_sCloseBracket))
    {
        ArgumentEntry* argument = new ArgumentEntry;
        m_oArguments.InsertTail(argument);
        if (!ParseArgument(argument->m_oValue, flags, false))
        {
            return false;
        }
        while (PeekToken(s_sComma) == true)
        {
            GetToken(s_sComma, false);
            argument = new ArgumentEntry;
            m_oArguments.InsertTail(argument);
            if (!ParseArgument(argument->m_oValue, flags, false))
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

// transition <condition> { actions goto state }
bool AMissionParser::ParseTransition()
{
    AMissionFSMTransition* transition = new AMissionFSMTransition;
    AParam param;
    unsigned int flags = 0;
    m_pState->m_oActions.InsertTail(transition);
    transition->m_pFunction = 0;
    transition->m_pTarget = 0;
    transition->m_pCompare = 0;
    if (!PeekToken(s_sOpenBrace))
    {
        // the left side: a function or a variable
        if (!GetTokenVarName())
        {
            return false;
        }
        if (PeekToken(s_sOpenBracket) == true)
        {
            if (!ParseAction(transition, m_szToken))
            {
                return false;
            }
        }
        else
        {
            transition->m_pFunction = m_pController->GetFunctionMap(s_sGetParamVarFn.GetString(0));
            if (!transition->m_pFunction)
            {
                return false;
            }
            int var = GetVarIndex(m_szToken);
            if (var < 0)
            {
                return false;
            }
            param = var;
            transition->m_oParams.SetNumParams(1);
            transition->m_oParams.SetParam(0, param);
        }
        if (PeekToken(s_sOpenBrace))
        {
            // no comparison: the left side has to be true
            transition->m_pCompare = &AParam::operator==;
            transition->m_pRightFunction = m_pController->GetFunctionMap(s_sGetParamOneFn.GetString(0));
            if (!transition->m_pRightFunction)
            {
                return false;
            }
            param = true;
            transition->m_oRightParams.SetNumParams(1);
            transition->m_oRightParams.SetParam(0, param);
        }
        else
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
            if (!ParseArgument(param, flags, false))
            {
                return false;
            }
            if (flags & ARGUMENT_VARIABLE)
            {
                transition->m_pRightFunction = m_pController->GetFunctionMap(s_sGetParamVarFn.GetString(0));
            }
            else
            {
                transition->m_pRightFunction = m_pController->GetFunctionMap(s_sGetParamOneFn.GetString(0));
            }
            if (!transition->m_pRightFunction)
            {
                return false;
            }
            transition->m_oRightParams.SetNumParams(1);
            transition->m_oRightParams.SetParam(0, param);
        }
    }
    if (!GetToken(s_sOpenBrace, false))
    {
        return false;
    }
    while (!PeekToken(s_sGoto) && !PeekToken(s_sDirect))
    {
        AMissionFSMAction* action;
        if (PeekToken(s_sAction) == true)
        {
            GetToken(s_sAction, false);
            action = new AMissionFSMAction;
            transition->m_oActions.InsertTail(action);
            if (!ParseAction(action, 0))
            {
                delete action;
                return false;
            }
        }
        else
        {
            if (GetTokenVarName() != true)
            {
                return false;
            }
            if (!ParseAssignment(&action))
            {
                return false;
            }
            transition->m_oActions.InsertTail(action);
        }
    }
    if (PeekToken(s_sDirect) == true)
    {
        GetToken(s_sDirect, false);
        transition->m_uiFlags |= AMissionFSMTransition::FLAG_DIRECT;
    }
    if (!GetToken(s_sGoto, false))
    {
        return false;
    }
    if (!GetTokenVarName())
    {
        return false;
    }
    TransitionEntry* entry = new TransitionEntry;
    entry->m_pTransition = transition;
    entry->m_sTarget = Toshi::TSystem::GetCStringPool()->Get(m_szToken);
    if (!GetToken(s_sCloseBrace, false))
    {
        return false;
    }
    m_oTransitions.InsertTail(entry);
    return true;
}

// variable = value, where the value is a constant, a variable or a function call. The variable's name is the
// last token read. Without a result pointer the action goes to the current state.
bool AMissionParser::ParseAssignment(AMissionFSMAction** result)
{
    AParam value;
    unsigned int flags = 0;
    int var = GetVarIndex(m_szToken);
    if (var < 0)
    {
        return false;
    }
    if (!GetToken(s_sAssign, false))
    {
        return false;
    }
    if (!ParseArgument(value, flags, true))
    {
        return false;
    }
    if (flags & ARGUMENT_VARIABLE)
    {
        if (var == value.GetInt32())
        {
            return false;
        }
        AMissionFSMAssignFromVar* action = new AMissionFSMAssignFromVar;
        if (result)
        {
            *result = action;
        }
        else
        {
            m_pState->m_oActions.InsertTail(action);
        }
        action->m_iVar = var;
        action->m_iSourceVar = value.GetInt32();
    }
    else if (flags & ARGUMENT_FUNCTION)
    {
        AMissionFSMAssignFromFn* action = new AMissionFSMAssignFromFn;
        if (result)
        {
            *result = action;
        }
        else
        {
            m_pState->m_oActions.InsertTail(action);
        }
        action->m_iVar = var;
        if (!ParseAction(action, value.GetString().GetString(0)))
        {
            return false;
        }
    }
    else
    {
        AMissionFSMAssignDirect* action = new AMissionFSMAssignDirect;
        if (result)
        {
            *result = action;
        }
        else
        {
            m_pState->m_oActions.InsertTail(action);
        }
        action->m_iVar = var;
        action->m_oValue = value;
    }
    return true;
}

bool AMissionParser::ParseArgument(AParam& value, unsigned int& flags, bool allowFunction)
{
    flags = 0;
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
        // a mission that is already loaded, or the one being read
        GetToken(s_sFSM, false);
        if (!GetTokenString())
        {
            return false;
        }
        AMissionFSM* fsm = m_pController->GetFSM(m_szToken);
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
        value = m_szToken;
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
        else if (GetTokenVarName() == true)
        {
            number = GetVarIndex(m_szToken);
            if (number < 0)
            {
                if (!allowFunction || !m_pController->GetFunctionMap(m_szToken))
                {
                    return false;
                }
                value = m_szToken;
                flags |= ARGUMENT_FUNCTION;
            }
            else
            {
                value = number;
                flags |= ARGUMENT_VARIABLE;
            }
        }
        else
        {
            return false;
        }
    }
    return true;
}

bool AMissionParser::ParseSpawn()
{
    AParam param;
    AMissionFSMAction* action = new AMissionFSMAction;
    m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
    action->m_pFunction = m_pController->GetFunctionMap(s_sSpawnMissionFn.GetString(0));
    if (!action->m_pFunction)
    {
        return false;
    }
    action->m_oParams.SetNumParams(1);
    if (!GetTokenString())
    {
        return false;
    }
    param = m_szToken;
    action->m_oParams.SetParam(0, param);
    return true;
}

bool AMissionParser::ParseInfo()
{
    AParam param;
    while (GetToken(s_sInfo, false) == true)
    {
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sInfoFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(2);
        if (!GetTokenString())
        {
            return false;
        }
        param = static_cast<int>(StringToMissionInfo(m_szToken));
        action->m_oParams.SetParam(0, param);
        if (!GetTokenString())
        {
            bool isFloat;
            int number;
            float floatNumber;
            if (!GetTokenNumber(isFloat, number, floatNumber))
            {
                return false;
            }
            if (isFloat)
            {
                param = floatNumber;
            }
            else
            {
                param = number;
            }
        }
        else
        {
            param = m_szToken;
        }
        action->m_oParams.SetParam(1, param);
    }
    return true;
}

bool AMissionParser::ParseSystemActive()
{
    AParam param;
    while (GetToken(s_sSystemActive, false) == true)
    {
        if (!GetTokenString())
        {
            return false;
        }
        param = static_cast<int>(StringToGameSystem(m_szToken));
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sSystemActiveFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(2);
        action->m_oParams.SetParam(0, param);
        if (GetToken(s_sTrue, false) == true)
        {
            param = true;
        }
        else if (GetToken(s_sFalse, false) == true)
        {
            param = false;
        }
        else
        {
            return false;
        }
        action->m_oParams.SetParam(1, param);
    }
    return true;
}

bool AMissionParser::ParseFeatureEnable()
{
    AParam param;
    while (GetToken(s_sFeatureEnable, false) == true)
    {
        if (!GetTokenString())
        {
            return false;
        }
        param = m_szToken;
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sFeatureEnableFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(1);
        action->m_oParams.SetParam(0, param);
    }
    return true;
}

bool AMissionParser::ParseFeatureDisable()
{
    AParam param;
    while (GetToken(s_sFeatureDisable, false) == true)
    {
        if (!GetTokenString())
        {
            return false;
        }
        param = m_szToken;
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sFeatureDisableFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(1);
        action->m_oParams.SetParam(0, param);
    }
    return true;
}

bool AMissionParser::ParseResearchDisable()
{
    AParam param;
    while (GetToken(s_sResearchComplete, false) == true)
    {
        if (!GetTokenString())
        {
            return false;
        }
        param = m_szToken;
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sResearchDisableFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(1);
        action->m_oParams.SetParam(0, param);
    }
    return true;
}

bool AMissionParser::ParseMailDisable()
{
    AParam param;
    while (GetToken(s_sMailDisable, false) == true)
    {
        if (!GetTokenString())
        {
            return false;
        }
        param = m_szToken;
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sMailDisableFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(1);
        action->m_oParams.SetParam(0, param);
    }
    return true;
}

bool AMissionParser::ParseFossilsEnable()
{
    AParam param;
    while (GetToken(s_sFossilsEnable, false) == true)
    {
        if (!GetTokenString())
        {
            return false;
        }
        param = m_szToken;
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sFossilsEnableFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(1);
        action->m_oParams.SetParam(0, param);
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        AMissionController::GetInstance()->UnlockFossilGround(pool->Get(m_szToken));
    }
    return true;
}

// .objparam objective value value value; missing values become empty texts
bool AMissionParser::ParseObjParam()
{
    AParam param;
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    while (GetToken(s_sObjParam, false) == true)
    {
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sObjParamFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(4);
        bool isFloat;
        int number;
        float floatNumber;
        if (!GetTokenNumber(isFloat, number, floatNumber))
        {
            return false;
        }
        param = number;
        action->m_oParams.SetParam(0, param);
        for (int i = 0; i < 3; i++)
        {
            if (GetTokenString() == true)
            {
                param = locale->Get(m_szToken);
                action->m_oParams.SetParam(i + 1, param);
            }
            else if (GetTokenNumber(isFloat, number, floatNumber) == true)
            {
                if (isFloat == true)
                {
                    param = floatNumber;
                }
                else
                {
                    param = number;
                }
                action->m_oParams.SetParam(i + 1, param);
            }
            else
            {
                Toshi::TWString empty(L"");
                param = locale->GetTemporary(empty);
                for (int j = i; j < 3; j++)
                {
                    action->m_oParams.SetParam(i + 1, param);       // the original does not use j here
                }
                break;
            }
        }
    }
    return true;
}

// .misparam value value value; missing values become empty texts
bool AMissionParser::ParseMisParam()
{
    AParam param;
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    while (GetToken(s_sMisParam, false) == true)
    {
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sMisParamFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(3);
        bool isFloat;
        int number;
        float floatNumber;
        for (int i = 0; i < 3; i++)
        {
            if (GetTokenString() == true)
            {
                param = locale->Get(m_szToken);
                action->m_oParams.SetParam(i, param);
            }
            else if (GetTokenNumber(isFloat, number, floatNumber) == true)
            {
                if (isFloat == true)
                {
                    param = floatNumber;
                }
                else
                {
                    param = number;
                }
                action->m_oParams.SetParam(i, param);
            }
            else
            {
                Toshi::TWString empty(L"");
                param = locale->GetTemporary(empty);
                for (int j = i; j < 3; j++)
                {
                    action->m_oParams.SetParam(i, param);       // the original does not use j here
                }
                break;
            }
        }
    }
    return true;
}

bool AMissionParser::ParseVars()
{
    while (GetToken(s_sVar, false) == true)
    {
        if (!GetTokenVarName())
        {
            return false;
        }
        VarEntry* var = new VarEntry;
        var->m_sName = Toshi::TSystem::GetCStringPool()->Get(m_szToken);
        m_oVars.InsertTail(var);
    }
    m_pFSM->m_iNumVars = m_oVars.Count();
    return true;
}

// .hint flag "message"
bool AMissionParser::ParseHint()
{
    AParam param;
    if (GetToken(s_sHint, false) == true)
    {
        bool isFloat;
        int flag;
        float floatNumber;
        if (!GetTokenNumber(isFloat, flag, floatNumber) || isFloat)
        {
            return false;
        }
        if (!GetTokenString())
        {
            return false;
        }
        param = m_szToken;
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sHintFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(2);
        action->m_oParams.SetParam(0, AParam(flag));
        action->m_oParams.SetParam(1, param);
    }
    return true;
}

// .objhint flag objective obj|tip|desc
bool AMissionParser::ParseHintObj()
{
    AParam param;       // the original makes one but does not use it
    int objective = -1;
    if (GetToken(s_sObjHint, false) == true)
    {
        bool isFloat;
        int flag;
        float floatNumber;
        if (!GetTokenNumber(isFloat, flag, floatNumber) || isFloat)
        {
            return false;
        }
        if (!GetTokenNumber(isFloat, objective, floatNumber) || isFloat)
        {
            return false;
        }
        int text = 0;
        if (PeekToken(s_sObj))
        {
            GetToken(s_sObj, false);
            text = 0;
        }
        else if (PeekToken(s_sTip))
        {
            GetToken(s_sTip, false);
            text = 1;
        }
        else if (PeekToken(s_sDesc))
        {
            GetToken(s_sDesc, false);
            text = 2;
        }
        AMissionFSMAction* action = new AMissionFSMAction;
        m_pFSM->m_oSetupState.m_oActions.InsertTail(action);
        action->m_pFunction = m_pController->GetFunctionMap(s_sHintObjFn.GetString(0));
        if (!action->m_pFunction)
        {
            return false;
        }
        action->m_oParams.SetNumParams(3);
        action->m_oParams.SetParam(0, AParam(flag));
        action->m_oParams.SetParam(1, AParam(objective));
        action->m_oParams.SetParam(2, AParam(text));
    }
    return true;
}

bool AMissionParser::ResolveTransitions()
{
    for (Toshi::TNodeList<TransitionEntry>::Iterator it = m_oTransitions.Begin(); it != m_oTransitions.End(); ++it)
    {
        it->m_pTransition->m_pTarget = 0;
        for (Toshi::TNodeList<StateEntry>::Iterator state = m_oStates.Begin(); state != m_oStates.End(); ++state)
        {
            if (state->m_sName.GetCString().CompareNoCase(it->m_sTarget.GetCString(), -1) == 0)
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

bool AMissionParser::ResolveSaveStates()
{
    for (Toshi::TNodeList<StateEntry>::Iterator it = m_oStates.Begin(); it != m_oStates.End(); ++it)
    {
        it->m_pState->m_pSaveState = 0;
        if (it->m_sSaveState.GetCString().CompareNoCase(it->m_sName.GetCString(), -1) == 0)
        {
            it->m_pState->m_pSaveState = it->m_pState;
        }
        else
        {
            for (Toshi::TNodeList<StateEntry>::Iterator state = m_oStates.Begin(); state != m_oStates.End(); ++state)
            {
                if (it->m_sSaveState.GetCString().CompareNoCase(state->m_sName.GetCString(), -1) == 0)
                {
                    it->m_pState->m_pSaveState = state->m_pState;
                    break;
                }
            }
            if (!it->m_pState->m_pSaveState)
            {
                return false;
            }
        }
    }
    return true;
}

int AMissionParser::GetVarIndex(const char* name)
{
    int index = 0;
    for (Toshi::TNodeList<VarEntry>::Iterator it = m_oVars.Begin(); it != m_oVars.End(); ++it)
    {
        if (it->m_sName.GetCString().Compare(name, -1) == 0)
        {
            return index;
        }
        index++;
    }
    return -1;
}

AMission::eMissionInfo AMissionParser::StringToMissionInfo(const char* name) const
{
    if (s_sInfoBudget.CompareNoCase(name, -1) == 0)
    {
        return AMission::MISSIONINFO_BUDGET;
    }
    if (s_sInfoSaveState.CompareNoCase(name, -1) == 0)
    {
        return AMission::MISSIONINFO_SAVESTATE;
    }
    if (s_sInfoObjectives.CompareNoCase(name, -1) == 0)
    {
        return AMission::MISSIONINFO_OBJECTIVES;
    }
    if (s_sInfoGiveResearch.CompareNoCase(name, -1) == 0)
    {
        return AMission::MISSIONINFO_GIVERESEARCH;
    }
    return AMission::MISSIONINFO_UNKNOWN;
}

const Toshi::TCString& AMissionParser::GameSystemToString(AGameController::GAMESYSTEMS system) const
{
    switch (system)
    {
    case AGameController::GAMESYSTEM_DNA:
        return s_sSystemDNA;
    case AGameController::GAMESYSTEM_ECONOMY:
        return s_sSystemEconomy;
    case AGameController::GAMESYSTEM_VISITORPOOL:
        return s_sSystemVisitorPool;
    case AGameController::GAMESYSTEM_CORPORATE:
        return s_sSystemCorporate;
    case AGameController::GAMESYSTEM_BUILDMENU:
        return s_sSystemBuildMenu;
    case AGameController::GAMESYSTEM_ENCLOSUREANALYSER:
        return s_sSystemEnclosureAnalyser;
    case AGameController::GAMESYSTEM_UNK40:
        return s_sSystemDNA2;
    case AGameController::GAMESYSTEM_MAIL:
        return s_sSystemMail;
    default:
        return s_sSystemUnknown;
    }
}

AGameController::GAMESYSTEMS AMissionParser::StringToGameSystem(const char* name) const
{
    if (s_sSystemDNA.CompareNoCase(name, -1) == 0)
    {
        return AGameController::GAMESYSTEM_DNA;
    }
    if (s_sSystemVisitorPool.CompareNoCase(name, -1) == 0)
    {
        return AGameController::GAMESYSTEM_VISITORPOOL;
    }
    if (s_sSystemEconomy.CompareNoCase(name, -1) == 0)
    {
        return AGameController::GAMESYSTEM_ECONOMY;
    }
    if (s_sSystemCorporate.CompareNoCase(name, -1) == 0)
    {
        return AGameController::GAMESYSTEM_CORPORATE;
    }
    if (s_sSystemBuildMenu.CompareNoCase(name, -1) == 0)
    {
        return AGameController::GAMESYSTEM_BUILDMENU;
    }
    if (s_sSystemEnclosureAnalyser.CompareNoCase(name, -1) == 0)
    {
        return AGameController::GAMESYSTEM_ENCLOSUREANALYSER;
    }
    if (s_sSystemDNA2.CompareNoCase(name, -1) == 0)
    {
        return AGameController::GAMESYSTEM_UNK40;
    }
    if (s_sSystemMail.CompareNoCase(name, -1) == 0)
    {
        return AGameController::GAMESYSTEM_MAIL;
    }
    return AGameController::GAMESYSTEM_NONE;
}

const Toshi::TCString& AMissionParser::MissionInfoToString(AMission::eMissionInfo info) const
{
    switch (info)
    {
    case AMission::MISSIONINFO_BUDGET:
        return s_sInfoBudget;
    case AMission::MISSIONINFO_SAVESTATE:
        return s_sInfoSaveState;
    case AMission::MISSIONINFO_OBJECTIVES:
        return s_sInfoObjectives;
    case AMission::MISSIONINFO_GIVERESEARCH:
        return s_sInfoGiveResearch;
    default:
        return s_sInfoUnknown;
    }
}
