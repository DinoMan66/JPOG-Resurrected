// AUnitBehaviourMgr: the behaviour functions and the machines read from the behaviour files.
#include "AUnitBehaviourMgr.h"
#include "AFSMParser.h"
#include "AFunctionMap.h"
#include "TNewDelete.h"

AUnitBehaviourMgr::AUnitBehaviourMgr()
{
    m_pFunctions = new Toshi::TNodeList<AFunctionMap>;
    m_pFSMs = new Toshi::TNodeList<AFSM>;
    m_pUnitFSMs = new Toshi::TNodeList<AUnitFSM>;
}

AFunctionMap* AUnitBehaviourMgr::RegisterBehaviourFn(const char* name, const AFnPtrWrapper& function,
                                                     int (__stdcall *convert)(const char* name))
{
    AFunctionMap* map = GetFunctionMap(name);
    if (map)
    {
        return map;
    }
    map = new AFunctionMap;
    map->m_sName = name;
    map->m_oFunction = function;
    map->m_pConvert = convert;
    m_pFunctions->InsertTail(map);
    return map;
}

void AUnitBehaviourMgr::LoadBehaviour(const Toshi::TCString& unitName, const Toshi::TCString& fileName, const Toshi::TCString& name,
                                      unsigned int behaviour)
{
    AUnitFSM* unitFSM = 0;
    bool forUnit = true;
    if (unitName.Length() == 0)
    {
        forUnit = false;
    }
    if (forUnit)
    {
        unitFSM = GetUnitFSM(unitName);
        if (!unitFSM)
        {
            unitFSM = new AUnitFSM;
            unitFSM->m_sName = unitName;
            m_pUnitFSMs->InsertTail(unitFSM);
        }
    }
    AFSM* fsm = GetFSM(name.GetString(0));
    if (!fsm)
    {
        AFSMParser parser;
        fsm = new AFSM;
        fsm->m_sName = name;
        if (!parser.LoadFSMFile(this, fileName, fsm, false))
        {
            delete fsm;
            return;
        }
        m_pFSMs->InsertTail(fsm);
    }
    if (forUnit)
    {
        unitFSM->m_apFSMs[behaviour] = fsm;
    }
}

void AUnitBehaviourMgr::LoadBehaviourCallable(const Toshi::TCString& fileName, const Toshi::TCString& name)
{
    if (GetFSM(name.GetString(0)))
    {
        return;
    }
    AFSMParser parser;
    AFSM* fsm = new AFSM;
    fsm->m_sName = name;
    if (!parser.LoadFSMFile(this, fileName, fsm, true))
    {
        delete fsm;
        return;
    }
    m_pFSMs->InsertTail(fsm);
}

AUnitFSM* AUnitBehaviourMgr::GetUnitFSM(const Toshi::TCString& name)
{
    Toshi::TNodeList<AUnitFSM>& list = *m_pUnitFSMs;
    for (Toshi::TNodeList<AUnitFSM>::Iterator it = list.Begin(); it != list.End(); ++it)
    {
        if (name.CompareNoCase(it->m_sName, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}

AFunctionMap* AUnitBehaviourMgr::GetFunctionMap(const char* name)
{
    Toshi::TNodeList<AFunctionMap>& list = *m_pFunctions;
    for (Toshi::TNodeList<AFunctionMap>::Iterator it = list.Begin(); it != list.End(); ++it)
    {
        if (it->m_sName.CompareNoCase(name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}

AFSM* AUnitBehaviourMgr::GetFSM(const char* name)
{
    Toshi::TNodeList<AFSM>& list = *m_pFSMs;
    for (Toshi::TNodeList<AFSM>::Iterator it = list.Begin(); it != list.End(); ++it)
    {
        if (it->m_sName.CompareNoCase(name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}
