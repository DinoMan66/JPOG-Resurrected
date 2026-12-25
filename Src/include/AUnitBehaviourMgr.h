// AUnitBehaviourMgr (SimJP.exe): the manager of the unit behaviours.
#ifndef AUNITBEHAVIOURMGR_H
#define AUNITBEHAVIOURMGR_H
#include "AFSM.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

struct AFnPtrWrapper;
struct AFunctionMap;

class AUnitBehaviourMgr : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitBehaviourMgr)

public:
    virtual ~AUnitBehaviourMgr();

public:
    AUnitBehaviourMgr();

public:
    void Create();
    AFunctionMap* RegisterBehaviourFn(const char* name, const AFnPtrWrapper& function, int (__stdcall *convert)(const char* name));
    // Reads a behaviour file unless its machine is loaded, and makes it the unit type's machine for a behaviour
    void LoadBehaviour(const Toshi::TCString& unitName, const Toshi::TCString& fileName, const Toshi::TCString& name, unsigned int behaviour);
    // Reads a machine that other machines call
    void LoadBehaviourCallable(const Toshi::TCString& fileName, const Toshi::TCString& name);
    AUnitFSM* GetUnitFSM(const Toshi::TCString& name);
    AFunctionMap* GetFunctionMap(const char* name);
    AFSM* GetFSM(const char* name);

private:
    /* 0x04 */ Toshi::TNodeList<AFunctionMap>* m_pFunctions;
    /* 0x08 */ Toshi::TNodeList<AFSM>* m_pFSMs;
    /* 0x0C */ Toshi::TNodeList<AUnitFSM>* m_pUnitFSMs;
};

#endif
